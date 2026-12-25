#pragma once
#include <WebSocketsServer.h>
#include <algorithm>

class BoundedWebSocketsServer : public WebSocketsServer {
public:
    using WebSocketsServer::WebSocketsServer;
protected:
    bool clientIsConnected(WSclient_t* client) override {
        if (client && client->tcp) {
            // WebSockets passes milliseconds to WiFiClient::setTimeout(), which
            // expects seconds in Arduino 2.0.17. Stream reads need milliseconds.
            static_cast<Stream&>(*client->tcp).setTimeout(WEBSOCKETS_TCP_TIMEOUT);
            // newClient() also sets the socket send timeout in seconds.
            // Correct it before a handshake/cleanup can close a full queue.
            if(client->status!=WSC_CONNECTED)
                setSocketSendDeadline(client->tcp->fd(),WEBSOCKETS_TCP_TIMEOUT);
        }
        return WebSocketsServer::clientIsConnected(client);
    }
    void handleNonWebsocketConnection(WSclient_t* client) override {
        if (!client) return;
        static const char reply[] = "HTTP/1.1 400 Bad Request\r\nConnection: close\r\nContent-Length: 0\r\n\r\n";
        if (client->tcp) boundedTcpWrite(*client->tcp, reinterpret_cast<const uint8_t*>(reply), sizeof(reply) - 1);
        WebSocketsServer::clientDisconnect(client);
    }
    size_t write(WSclient_t* client, uint8_t* data, size_t length) override {
        if (!client || !client->tcp) return 0;
        return boundedTcpWrite(*client->tcp, data, length);
    }
};

BoundedWebSocketsServer realtime(81, "", "");
bool realtimeSnapshot = false;
uint32_t realtimeCheckedAt = 0, realtimeSentAt = 0, realtimeDiagnosticsAt = 0;
uint32_t realtimeFingerprint = 0;
uint32_t realtimeSequence = 0;

void beginRealtime() {
    realtime.onEvent([](uint8_t client, WStype_t type, uint8_t*, size_t) {
        if (type == WStype_CONNECTED) realtimeSnapshot = true;
        // This channel only publishes measurements. All incoming app messages
        // are ignored, so it cannot trigger SD formatting or heating writes.
        if (type == WStype_BIN || type == WStype_TEXT) realtime.disconnect(client);
    });
    realtime.begin();
    realtime.enableHeartbeat(15000, 3000, 2);
}

void tickRealtime(GoveeReceiver& receiver, bool flashReady, uint32_t roomTime, int16_t roomTemp, uint16_t roomHumidity) {
    realtime.loop();
    if (!realtime.connectedClients()) return;
    const uint32_t now = millis();
    if (!realtimeSnapshot && now - realtimeCheckedAt < 500) return;
    realtimeCheckedAt = now;
    const auto room = receiver.latest();
    uint32_t fingerprint = uint32_t(room.received) ^ heating.responses ^ heating.timeouts ^ heating.syncs;
    auto mix = [&fingerprint](uint32_t v) { fingerprint = (fingerprint * 16777619U) ^ v; };
    mix(sdReady); mix(sdErrors); mix(sdMaintenance); mix(probe1.readAttempts); mix(probe2.readAttempts);
    mix(hardwareSequence); mix(roomTime); mix(chipTemperature.lastMs);
    mix(probe1.valid); mix(probe2.valid);
    for (const auto& metric : heatingMetrics) { mix(metric.receivedAt); mix(metric.fresh(now)); }
    if (realtimeSnapshot || fingerprint != realtimeFingerprint || now - realtimeSentAt >= 5000) {
        BoundedText packet(dashboardJsonBuffer,sizeof dashboardJsonBuffer);
        char part[400];
        snprintf(part, sizeof(part), "{\"type\":\"live\",\"uptime\":%llu,\"rssi\":%ld,\"room\":{\"scanning\":%s",
            static_cast<unsigned long long>(esp_timer_get_time() / 1000000ULL),
            static_cast<long>(WiFi.RSSI()), receiver.started() ? "true" : "false");
        packet += part;
        if (room.received) {
            snprintf(part, sizeof(part), ",\"address\":\"%s\",\"temperature\":%.2f,\"humidity\":%.2f,"
                "\"battery\":%d,\"rssi\":%d,\"age\":%lld,\"point\":[%lu,%.2f,%.2f]}", room.address,
                room.temperature / 100.0, room.humidity / 100.0, room.battery, room.rssi,
                static_cast<long long>((esp_timer_get_time() - room.received) / 1000000),
                (unsigned long)roomTime, roomTemp / 100.0, roomHumidity / 100.0);
            packet += part;
        } else packet += "}";
        snprintf(part, sizeof(part), ",\"hardware\":{\"optolink\":{\"syncs\":%lu,\"responses\":%lu,\"timeouts\":%lu,\"rejected\":%lu},"
            "\"sd\":{\"ready\":%s,\"errors\":%lu,\"busy\":%s},\"values\":[",
            (unsigned long)heating.syncs, (unsigned long)heating.responses, (unsigned long)heating.timeouts,
            (unsigned long)heating.rejected, sdReady ? "true" : "false", (unsigned long)sdErrors,
            sdMaintenance ? "true" : "false");
        packet += part;
        for (size_t i = 0; i < heatingMetricCount + 2; ++i) {
            char value[32] = "null";
            uint32_t receivedAt = 0;
            int devices = -1;
            if (i < heatingMetricCount) {
                const auto& metric = heatingMetrics[i];
                if(unusedA1(metric.address))continue;
                if (metric.fresh(now))
                    snprintf(value, sizeof(value), "%.4f", metric.value);
                receivedAt = metric.receivedAt;
            } else {
                const auto& probe = i == heatingMetricCount ? probe1 : probe2;
                if (probe.valid) snprintf(value, sizeof(value), "%.4f", probe.value);
                receivedAt = probe.receivedAt;
                devices = probe.count;
            }
            snprintf(part, sizeof(part), "%s[%u,%s,%ld,%d]", i ? "," : "", unsigned(i), value,
                receivedAt ? static_cast<long>((now - receivedAt) / 1000) : -1L, devices);
            packet += part;
        }
        packet += "],\"points\":[";
        const size_t count = std::min(size_t(hardwareSequence - realtimeSequence), std::min(hardwareHistoryCount, size_t(32)));
        for (size_t i = 0; i < count; ++i) {
            const auto& point = hardwareHistory[(hardwareHistoryNext + hardwareHistoryCapacity - count + i) % hardwareHistoryCapacity];
            snprintf(part, sizeof(part), "%s[%lu,%u,%.4f]", i ? "," : "", (unsigned long)point.timestamp, unsigned(point.metric), point.value);
            packet += part;
        }
        packet += "]}";
        chipTemperature.append(packet);
        packet += "}";
        if(!packet.length())return;
        realtime.broadcastTXT(packet.c_str(),packet.length());
        realtimeSequence = hardwareSequence;
        realtimeFingerprint = fingerprint;
        realtimeSentAt = now;
    }
    if (realtimeSnapshot || now - realtimeDiagnosticsAt >= 2000) {
        const auto diagnostics = diagnosticsJson(receiver, flashReady, true);
        if (diagnostics.length()) {
            realtime.broadcastTXT(diagnostics.c_str(),diagnostics.length());
        }
        realtimeDiagnosticsAt = now;
    }
    realtimeSnapshot = false;
}
