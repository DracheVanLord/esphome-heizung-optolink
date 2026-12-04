"""Read-only HTTP reuse, framing, close and client-fairness regression on ESP."""
import argparse
from contextlib import closing
import http.client
import json
import time

parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('host')
args=parser.parse_args()
with closing(http.client.HTTPConnection(args.host,timeout=5)) as conn:
    local=None
    for path in ['/api/status','/api/diagnostics','/api/hardware/history','/api/status']*5:
        conn.request('GET',path)
        response=conn.getresponse();body=response.read()
        assert response.status==200
        assert response.getheader('Connection').lower()=='keep-alive'
        json.loads(body)
        assert conn.sock, 'Server did not retain the connection'
        port=conn.sock.getsockname()[1]
        if local is None: local=port
        assert local==port,'Unexpected replacement connection'
    print('20 complete JSON responses on one TCP connection',flush=True)
    # A client paused between requests must not monopolize this serial server.
    started=time.monotonic()
    with closing(http.client.HTTPConnection(args.host,timeout=5)) as other:
        other.request('GET','/api/status',headers={'Connection':'close'})
        response=other.getresponse();json.loads(response.read())
        assert response.getheader('Connection').lower()=='close'
    elapsed=time.monotonic()-started
    assert elapsed<1.5,elapsed
    print('Idle reusable client yields to next client in',round(elapsed,3),'seconds',flush=True)
