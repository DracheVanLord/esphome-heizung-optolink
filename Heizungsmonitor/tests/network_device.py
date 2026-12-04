"""Read-only smoke/backpressure test against a locally connected dashboard."""
import base64
import gzip
import http.client
import json
import os
import socket
import sys
import time


host = sys.argv[1]
transfers = {}


def get_body(path):
    connection = http.client.HTTPConnection(host, timeout=5)
    started = time.monotonic()
    try:
        connection.request('GET', path, headers={'Connection': 'close', 'Accept-Encoding': 'gzip'})
        response = connection.getresponse()
        body = response.read()
        assert response.status == 200, (path, response.status)
        encoding = response.getheader('Content-Encoding', '')
        transfers[path] = {'encoding': encoding, 'bytes': len(body)}
        if encoding == 'gzip':
            body = gzip.decompress(body)
        return body, time.monotonic() - started
    finally:
        connection.close()


def get_json(path):
    body, elapsed = get_body(path)
    return json.loads(body), elapsed


baseline, _ = get_json('/api/status')
previous_uptime = baseline['uptime']
idle = socket.create_connection((host,80),timeout=5)
try:
    time.sleep(.1)
    idle_state,idle_elapsed=get_json('/api/status')
    assert idle_elapsed<1.5,('Idle browser preconnection blocked HTTP',idle_elapsed)
    assert idle_state['uptime']>=previous_uptime
    previous_uptime=idle_state['uptime']
finally:idle.close()
print(json.dumps({'phase':'idle_preconnection','status_seconds':round(idle_elapsed,3)}),flush=True)
http_partial = socket.create_connection((host, 80), timeout=5)
try:
    http_partial.sendall(f'GET /api/status HTTP/1.1\r\nHost: {host}\r\nX-Incomplete: value'.encode('ascii'))
    time.sleep(0.1)
    http_state, http_elapsed = get_json('/api/status')
    assert http_elapsed < 2.5, ('HTTP parser blocked', http_elapsed)
    assert http_state['uptime'] >= previous_uptime
    previous_uptime = http_state['uptime']
finally:
    http_partial.close()
print(json.dumps({'phase':'partial_http_header','status_seconds':round(http_elapsed,3)}),flush=True)
partial = socket.create_connection((host, 81), timeout=5)
try:
    partial.sendall(f'GET / HTTP/1.1\r\nHost: {host}:81\r\nUpgrade: websock'.encode('ascii'))
    time.sleep(0.1)
    partial_state, partial_elapsed = get_json('/api/status')
    assert partial_state['uptime'] >= previous_uptime, 'ESP32 restarted during partial header'
    previous_uptime = partial_state['uptime']
finally:
    partial.close()
print(json.dumps({'phase':'partial_header', 'status_seconds':round(partial_elapsed, 3)}, ensure_ascii=True), flush=True)
peers = []
latencies = []
try:
    # These peers advertise a small receive buffer, then stop consuming data.
    stalled_ws = socket.socket()
    stalled_ws.setsockopt(socket.SOL_SOCKET, socket.SO_RCVBUF, 1024)
    stalled_ws.settimeout(5)
    stalled_ws.connect((host, 81))
    peers.append(stalled_ws)
    key = base64.b64encode(os.urandom(16)).decode('ascii')
    request = (f'GET / HTTP/1.1\r\nHost: {host}:81\r\nUpgrade: websocket\r\n'
               f'Connection: Upgrade\r\nSec-WebSocket-Key: {key}\r\n'
               f'Sec-WebSocket-Version: 13\r\nOrigin: http://{host}\r\n\r\n')
    stalled_ws.sendall(request.encode('ascii'))
    headers = bytearray()
    while not headers.endswith(b'\r\n\r\n') and len(headers) < 4096:
        byte = stalled_ws.recv(1)
        assert byte, 'WebSocket handshake interrupted'
        headers.extend(byte)
    assert headers.startswith(b'HTTP/1.1 101'), bytes(headers[:100])

    stalled_http = socket.socket()
    stalled_http.setsockopt(socket.SOL_SOCKET, socket.SO_RCVBUF, 1024)
    stalled_http.settimeout(5)
    stalled_http.connect((host, 80))
    peers.append(stalled_http)
    # The embedded HTML remains large even when the history is empty.
    stalled_http.sendall(f'GET / HTTP/1.1\r\nHost: {host}\r\nConnection: close\r\n\r\n'.encode('ascii'))

    for _ in range(20):
        state, elapsed = get_json('/api/status')
        assert state['uptime'] >= previous_uptime, 'ESP32 restarted during the test'
        previous_uptime = state['uptime']
        latencies.append(elapsed)
        time.sleep(1)
finally:
    for peer in peers:
        peer.close()

print(json.dumps({
    'phase': 'backpressure', 'samples': len(latencies),
    'max_status_seconds': round(max(latencies), 3),
    'uptime_start': baseline['uptime'], 'uptime_end': previous_uptime,
    'network_write_aborts': state.get('networkWriteAborts'),
}, ensure_ascii=True), flush=True)

# Verify complete JSON bodies and the declared Content-Length on both histories.
room, _ = get_json('/api/room/history')
hardware, _ = get_json('/api/hardware/history')
checks, _ = get_json('/api/diagnostics')
html, html_elapsed = get_body('/')
assert b'</html>' in html, 'Dashboard HTML incomplete'
assert transfers['/']['encoding'] == 'gzip', 'Dashboard did not negotiate gzip'
print(json.dumps({
    'samples': len(latencies), 'max_status_seconds': round(max(latencies), 3),
    'uptime_start': baseline['uptime'], 'uptime_end': previous_uptime,
    'network_write_aborts': state.get('networkWriteAborts'),
    'max_loop_pause_ms': state.get('maxLoopPauseMs'),
    'partial_header_seconds': round(partial_elapsed, 3),
    'room_history_rows': len(room['rows']), 'hardware_history_rows': len(hardware['rows']),
    'dashboard_bytes': len(html), 'dashboard_seconds': round(html_elapsed, 3),
    'dashboard_transfer': transfers['/'],
    'checks': checks['checks'],
}, ensure_ascii=True), flush=True)
