#pragma once
#include <WiFi.h>
#include <WebServer.h>
#include <lwip/sockets.h>
#include <cerrno>
#include "network_write.h"
#include "bounded_text.h"
#include "fixed_routes.h"

// HTTP diagnostics and WebSocket publication run sequentially on loopTask.
// Neither needs a fresh multi-kilobyte heap allocation for every update.
char dashboardJsonBuffer[4096];

uint32_t networkWriteAborts = 0, lastHttpInput = 0;
// Keep a stalled HTTP receiver from delaying other dashboard requests.
// WebSocket writes use their independent 250 ms budget.
constexpr uint32_t httpWriteTimeoutMs = 1000;

void setSocketSendDeadline(int socket, uint32_t timeoutMs) {
    if(socket<0)return;
    timeval timeout{};
    timeout.tv_sec=timeoutMs/1000;
    timeout.tv_usec=(timeoutMs%1000)*1000;
    // lwIP also uses SO_SNDTIMEO while closing a full TCP send queue. A
    // Stream timeout alone leaves close()/shutdown() waiting independently.
    if(::setsockopt(socket,SOL_SOCKET,SO_SNDTIMEO,&timeout,sizeof timeout)!=0)
        Serial.println("Netzwerk: Socket-Zeitgrenze konnte nicht gesetzt werden.");
}

void closeIncompleteClient(WiFiClient& client) {
    if(client.fd()>=0){
        setSocketSendDeadline(client.fd(),250);
        ::shutdown(client.fd(),SHUT_RDWR);
    }
    client.stop();
}

// Arduino 2.0.17 WiFiClient::write can wait repeatedly inside a single call.
// Use nonblocking socket sends so our deadline also covers that inner wait.
size_t boundedTcpWrite(WiFiClient& client, const uint8_t* data, size_t length,
                       uint32_t timeoutMs = 250) {
    if (!length) return 0;
    const int socket = client.fd();
    if (!data || socket < 0) return 0;
    setSocketSendDeadline(socket,timeoutMs);
    const size_t sent = writeWithDeadline(data, length, timeoutMs,
        [socket](const uint8_t* bytes, size_t count) -> ptrdiff_t {
            const int result = ::send(socket, bytes, count, MSG_DONTWAIT);
            if (result < 0 && (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR)) return 0;
            return result;
        }, [] { return uint32_t(millis()); }, [] { delay(1); });
    // A partially sent HTTP response or WebSocket frame must not be reused.
    if (sent != length) {
        ++networkWriteAborts;
        // WebServer::client() returns a shared copy. stop() on that copy alone
        // leaves the server's socket alive in Arduino 2.0.17.
        closeIncompleteClient(client);
    }
    return sent;
}

class BoundedWebServer : public WebServer {
public:
    using WebServer::WebServer;
    // WebServer takes ownership of handlers registered with addHandler.
    template<size_t N>
    void on(const char (&path)[N], HTTPMethod method, FixedRoutes::Callback callback) {
        if (!fixed) {
            fixed = new FixedRoutes;
            addHandler(fixed);
        }
        if (!fixed->append(path,method,callback)) WebServer::on(path,method,callback);
    }
    void on(const Uri& path, HTTPMethod method, THandlerFunction callback, THandlerFunction upload) {
        WebServer::on(path, method, callback, upload);
    }
private:
    FixedRoutes* fixed = nullptr;
public:
    void handleClient() override {
        // Accept before the base parser so even a newly accepted connection
        // gets a millisecond Stream timeout. WiFiClient::setTimeout uses
        // seconds and the previous send timeout can otherwise survive reuse.
        if (_currentStatus == HC_NONE) {
            _currentClient = _server.available();
            if (!_currentClient) { if (_nullDelay) delay(1); return; }
            _currentStatus = HC_WAIT_READ;
            _statusChange = millis();
        }
        // Browsers may preconnect without sending headers. The base server's
        // five-second wait otherwise holds up real requests and receive RAM.
        if(_currentStatus==HC_WAIT_READ&&!_currentClient.available()&&uint32_t(millis()-_statusChange)>=250){
            closeIncompleteClient(_currentClient);_currentClient=WiFiClient();_currentStatus=HC_NONE;return;
        }
        static_cast<Stream&>(_currentClient).setTimeout(250);
        // Restore the SDK's original one-response lifecycle. The experimental
        // keep-alive parser replacement did not pass the stability comparison.
        if(_currentStatus==HC_WAIT_READ && _currentClient.available())lastHttpInput=millis();
        WebServer::handleClient();
    }
    // Arduino's chunk footer bypasses its virtual writer. Keep every byte of
    // our streamed responses on the same bounded socket path.
    void sendContent(const char* data, size_t length) {
        if (_chunked) {
            writeHttpChunks(reinterpret_cast<const uint8_t*>(data),length,
                [this](const uint8_t* bytes,size_t count){return _currentClientWrite(reinterpret_cast<const char*>(bytes),count);});
            if (!length) _chunked=false;
        }else if(length)_currentClientWrite(data,length);
    }
    void sendContent(const String& data) {sendContent(data.c_str(),data.length());}
    void sendContent(const char* data) {sendContent(data,strlen(data));}
protected:
    size_t _currentClientWrite(const char* data, size_t length) override {
        return boundedTcpWrite(_currentClient, reinterpret_cast<const uint8_t*>(data), length, httpWriteTimeoutMs);
    }
    size_t _currentClientWrite_P(PGM_P data, size_t length) override {
        return boundedTcpWrite(_currentClient, reinterpret_cast<const uint8_t*>(data), length, httpWriteTimeoutMs);
    }
};
