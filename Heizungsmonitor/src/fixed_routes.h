#pragma once
// Only literal GET/POST paths with captureless callbacks belong here.
// Arduino still owns request parsing, file uploads, raw OTA and 404 handling.
class FixedRoutes final : public RequestHandler {
public:
    using Callback = void (*)();
    bool append(const char* path, HTTPMethod method, Callback callback) {
        if (count == capacity) return false;
        entries[count++] = {path, method, callback};
        return true;
    }
    bool canHandle(HTTPMethod method, String path) override {
        return find(method, path) != nullptr;
    }
    bool handle(WebServer&, HTTPMethod method, String path) override {
        const auto callback = find(method, path);
        if (!callback) return false;
        callback();
        return true;
    }
private:
    struct Entry { const char* path; HTTPMethod method; Callback callback; };
    static constexpr unsigned capacity = 48;
    Entry entries[capacity];
    unsigned count = 0;
    Callback find(HTTPMethod method, const String& path) const {
        for (unsigned i = 0; i < count; ++i) {
            const auto& entry = entries[i];
            if (method == entry.method && path == entry.path) return entry.callback;
        }
        return nullptr;
    }
};
