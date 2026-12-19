#include <cassert>
#include <string>
using String = std::string;
enum HTTPMethod { HTTP_GET, HTTP_POST };
struct WebServer {};
struct RequestHandler {
    virtual bool canHandle(HTTPMethod,String)=0;
    virtual bool handle(WebServer&,HTTPMethod,String)=0;
};
#include "fixed_routes.h"
int main() {
    FixedRoutes routes;
    WebServer server;
    static int calls=0;
    assert(routes.append("/api/codes",HTTP_GET,[]{++calls;}));
    assert(routes.append("/api/codes",HTTP_POST,[]{calls+=10;}));
    assert(!routes.canHandle(HTTP_POST,"/api/ota/data"));
    assert(!routes.handle(server,HTTP_GET,"/api/codes/"));
    assert(routes.handle(server,HTTP_GET,"/api/codes") && calls==1);
    assert(routes.handle(server,HTTP_POST,"/api/codes") && calls==11);
    for(int i=2;i<48;++i)assert(routes.append("/x",HTTP_GET,[]{}));
    assert(!routes.append("/fallback",HTTP_GET,[]{}));
    assert(!routes.handle(server,HTTP_POST,"/x"));
}
