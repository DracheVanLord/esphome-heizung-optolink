#pragma once
#include <WiFi.h>
#include <WebServer.h>
#include <lwip/sockets.h>
#include <cerrno>
#include "network_write.h"

uint32_t networkWriteAborts = 0;
// Allow a TCP retransmission on the weak radio link; WebSocket writes keep
// their independent 250 ms budget. No write can wait without a deadline.
constexpr uint32_t httpWriteTimeoutMs = 2500;

// Arduino 2.0.17 WiFiClient::write can wait repeatedly inside a single call.
// Use nonblocking socket sends so our deadline also covers that inner wait.
size_t boundedTcpWrite(WiFiClient& client, const uint8_t* data, size_t length,
                       uint32_t timeoutMs = 250) {
    if (!length) return 0;
    const int socket = client.fd();
    if (!data || socket < 0) return 0;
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
        ::shutdown(socket, SHUT_RDWR);
        client.stop();
    }
    return sent;
}

class BoundedWebServer : public WebServer {
public:
    using WebServer::WebServer;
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
        static_cast<Stream&>(_currentClient).setTimeout(250);
        WebServer::handleClient();
    }
protected:
    size_t _currentClientWrite(const char* data, size_t length) override {
        return boundedTcpWrite(_currentClient, reinterpret_cast<const uint8_t*>(data), length, httpWriteTimeoutMs);
    }
    size_t _currentClientWrite_P(PGM_P data, size_t length) override {
        return boundedTcpWrite(_currentClient, reinterpret_cast<const uint8_t*>(data), length, httpWriteTimeoutMs);
    }
};
