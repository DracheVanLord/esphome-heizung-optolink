"""Read-only WebSocket regression: both live and diagnostic frames must be valid JSON."""
import argparse
import base64
import hashlib
import json
import os
import socket
import struct
import time

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('host')
args = parser.parse_args()
with socket.create_connection((args.host, 81), 5) as sock:
    sock.settimeout(8)
    key = base64.b64encode(os.urandom(16)).decode()
    sock.sendall((f'GET / HTTP/1.1\r\nHost: {args.host}:81\r\nUpgrade: websocket\r\n'
                  f'Connection: Upgrade\r\nSec-WebSocket-Key: {key}\r\nSec-WebSocket-Version: 13\r\n\r\n').encode())
    stream = sock.makefile('rb')
    assert b'101' in stream.readline()
    headers = {}
    while True:
        line = stream.readline()
        if line == b'\r\n': break
        assert line, 'Incomplete handshake'
        name, value = line.decode().split(':', 1)
        headers[name.lower()] = value.strip()
    expected = base64.b64encode(hashlib.sha1((key+'258EAFA5-E914-47DA-95CA-C5AB0DC85B11').encode()).digest()).decode()
    assert headers['sec-websocket-accept'] == expected
    found = set()
    deadline = time.monotonic()+10
    def exact(size):
        result = stream.read(size)
        assert len(result) == size, 'Truncated frame'
        return result
    while found != {'live', 'diagnostics'} and time.monotonic() < deadline:
        first, second = exact(2)
        assert first & 0x80 and not second & 0x80
        size = second & 127
        if size == 126: size = struct.unpack('!H', exact(2))[0]
        elif size == 127: size = struct.unpack('!Q', exact(8))[0]
        assert size <= 16384
        payload = exact(size)
        opcode = first & 15
        if opcode == 9:
            mask = os.urandom(4)
            sock.sendall(bytes([0x8A, 0x80 | size])+mask+bytes(v ^ mask[i%4] for i,v in enumerate(payload)))
        elif opcode == 1:
            packet = json.loads(payload)
            if packet['type'] == 'live': assert isinstance(packet['hardware']['values'], list)
            if packet['type'] == 'diagnostics':
                assert len(packet['data']['checks']) == 8
                assert all({'name','state','message'} <= check.keys() for check in packet['data']['checks'])
            found.add(packet['type'])
            print(packet['type'], len(payload), 'bytes: valid JSON', flush=True)
    assert found == {'live', 'diagnostics'}, found
    sock.sendall(b'\x88\x82\x00\x00\x00\x00\x03\xe8')
    stream.close()
