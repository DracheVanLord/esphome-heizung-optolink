"""Loopback-only UI fixture. Never proxies a POST to the heating system."""
import json
import re
from pathlib import Path
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

PROJECT = Path(__file__).resolve().parents[1]
page = (PROJECT / 'src/dashboard.h').read_text(encoding='utf-8').split('R"HTML(', 1)[1].rsplit(')HTML";', 1)[0]
page = page.replace('<main>', '<main><p style="padding:16px;border:2px solid #ffc688">ENTWICKLUNGSVORSCHAU · TESTDATEN · keine Verbindung zur Heizung</p>')
controls = []
for key, name, unit, addr, low, high, step, expert in re.findall(r'\{"([^"]+)","([^"]+)","([^"]*)",0x([A-Fa-f0-9]+),(-?\d+),(-?\d+),(\d+)(,true)?\}', (PROJECT/'src/control_policy.h').read_text(encoding='utf-8')):
    controls.append(dict(key=key, name=name, unit=unit, address='0x'+addr, minimum=int(low)/10, maximum=int(high)/10, step=int(step)/10, expert=bool(expert), value=None, at=0))


class Preview(BaseHTTPRequestHandler):
    def log_message(self, *_):
        pass

    def respond(self, code, data, kind='application/json'):
        payload = data.encode('utf-8') if isinstance(data, str) else json.dumps(data).encode('utf-8')
        self.send_response(code)
        self.send_header('Content-Type', kind+'; charset=utf-8')
        self.send_header('Cache-Control', 'no-store')
        self.send_header('Content-Length', str(len(payload)))
        self.end_headers()
        self.wfile.write(payload)

    def do_GET(self):
        path = self.path.split('?')[0]
        if path == '/': return self.respond(200, page, 'text/html')
        if path == '/api/auth/status': return self.respond(200, dict(configured=True, authenticated=False))
        if path == '/api/control': return self.respond(200, dict(writes_enabled=False, controls=controls))
        if path == '/api/schedules': return self.respond(200, dict(device=0x2098, revision=2, profile_known=True, active=False, writes_enabled=False, groups=[[dict(raw='2b4078abffffffff', fresh=True, at=1795990000) for _ in range(7)] for _ in range(4)]))
        if path == '/api/codes/docs': return self.respond(200, json.loads((PROJECT/'data/coding_docs.json').read_text(encoding='utf-8')))
        if path == '/api/codes': return self.respond(200, dict(profile='V200KW2', device=0x2098, revision=2, active=False, state='complete', position=133, values=[[None, None]]*133, supported=[True]*133))
        if path == '/api/oil-rate': return self.respond(200, 250)
        return self.respond(404, {})

    def do_POST(self):
        self.respond(401, dict(error='Entwicklungsvorschau: keine Geräteaktionen.'))


if __name__ == '__main__':
    print('UI fixture: http://127.0.0.1:8765', flush=True)
    ThreadingHTTPServer(('127.0.0.1', 8765), Preview).serve_forever()
