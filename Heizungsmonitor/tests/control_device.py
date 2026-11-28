"""Opt-in device test: only simulation and rejection; never changes heater values.

python tests/control_device.py http://device-ip path/to/local-maintenance-key.txt
The maintenance key is read locally and never printed.
"""
import json
import sys
import urllib.error
import urllib.parse
import urllib.request
from pathlib import Path

base = sys.argv[1].rstrip('/')
secret = Path(sys.argv[2]).read_text().strip()
assert len(secret) == 32


def request(path, data=None, expected=200, origin=None, authenticated=True):
    headers = {'Origin': origin or base, 'X-Heizungsmonitor': 'control'}
    if authenticated:
        headers['X-Maintenance-Key'] = secret
    req = urllib.request.Request(base + path, headers=headers,
        data=urllib.parse.urlencode(data).encode() if data is not None else None)
    try:
        with urllib.request.urlopen(req, timeout=20) as res:
            status, body = res.status, res.read()
    except urllib.error.HTTPError as exc:
        status, body = exc.code, exc.read()
    assert status == expected, (path, status, expected)
    return json.loads(body) if expected == 200 else body


state = request('/api/control')
assert state['writes_enabled'] is False and state['mode'] == 'simulation_only'
assert len(state['controls']) >= 7
valid = {'key': 'normal_m2', 'tenths': '200', 'confirmation': 'SIMULIEREN'}
request('/api/control/preview', valid, expected=403, authenticated=False)
request('/api/control/preview', valid, expected=403, origin='http://untrusted.invalid')
for patch in [{'key': '0x5706'}, {'tenths': '201'}, {'tenths': '9999'},
              {'tenths': 'NaN'}, {'confirmation': ''}]:
    request('/api/control/preview', {**valid, **patch}, expected=400)
request('/api/control/apply', valid, expected=423)
request('/api/control/apply', expected=404)
result = request('/api/control/preview', valid)
assert result['simulated'] is True and result['transmitted'] is False
assert result['validated'] is True
expert = {**valid, 'key': 'circ_interval', 'tenths': '50'}
request('/api/control/preview', expert, expected=400)
request('/api/control/preview', {**expert, 'expert_confirmation': 'EXPERTE', 'tenths': '80'}, expected=400)
result = request('/api/control/preview', {**expert, 'expert_confirmation': 'EXPERTE'})
assert result['simulated'] is True and result['transmitted'] is False
print('Owner authentication, CSRF, input validation, permanent write lock and simulation passed.')
