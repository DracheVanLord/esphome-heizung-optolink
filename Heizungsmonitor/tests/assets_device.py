"""Read-only test of the split website and historical data on a physical ESP."""
import argparse
from datetime import datetime, timezone
import gzip
import hashlib
import http.client
import json
import math
import re
import struct
import time

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('host')
parser.add_argument('--expect-no-heating', action='store_true')
parser.add_argument('--day', required=True, help='An existing UTC archive day, YYYY-MM-DD')
args = parser.parse_args()


def get(path):
    for attempt in range(3):
        client = http.client.HTTPConnection(args.host, timeout=8)
        try:
            client.request('GET', path, headers={'Accept-Encoding': 'gzip', 'Connection': 'close'})
            response = client.getresponse()
            body = response.read()
            assert response.status == 200, (path, response.status)
            if response.getheader('Content-Encoding') == 'gzip':
                body = gzip.decompress(body)
            return body
        except (OSError, http.client.HTTPException):
            if attempt == 2:
                raise
            time.sleep(.35)
        finally:
            client.close()


system = json.loads(get('/api/system'))
page = get('/').decode('utf-8')
assert '</html>' in page and 'dashboard-bootstrap' in page and len(page.encode()) <= 6144
version, part_size = re.search(r"const version='([0-9a-f]{20})',partBytes=(\d+);", page).groups()
packed_size, raw_size = map(int, re.search(r'const size=compressed\?(\d+):(\d+);', page).groups())
packed = bytearray()
for part, offset in enumerate(range(0, packed_size, int(part_size))):
    body = get(f'/assets/dashboard?v={version}&format=gzip&part={part}')
    assert len(body) == min(int(part_size), packed_size - offset)
    packed.extend(body)
document = gzip.decompress(packed)
assert len(document) == raw_size and hashlib.sha256(document + packed).hexdigest()[:20] == version
app = document.decode('utf-8').split('<script>',1)[1].split('</script>',1)[0].encode('utf-8')
catalog = json.loads(re.search(r'const hardwareCatalog=(\[.*?\]);', app.decode('utf-8')).group(1))
assert any(f['address'] == '0x0802' for f in catalog)
assert 'registerHardwareSeries(hardwareCatalog)' in app.decode('utf-8')
live = json.loads(get('/api/hardware'))
if args.expect_no_heating:
    assert live['optolink']['responses'] == 0
day = int(datetime.fromisoformat(args.day).replace(tzinfo=timezone.utc).timestamp())
meta = json.loads(get(f'/api/archive/meta?day={day}'))
body = get(f'/api/archive/raw?day={day}&cursor=0&version={meta["bytes"]}&boot={meta["bootHash"]}')
assert len(body) % 12 == 0
historical = [(t, meta['keys'][key], value) for t, value, key, flags in struct.iter_unpack('<IfHH', body)]
temperatures = [v for t, key, v in historical if key == '0x0802' and math.isfinite(v)]
assert temperatures, 'Historical boiler samples missing despite an available SD day'
after = json.loads(get('/api/system'))
assert after['boots'] == system['boots']
print(json.dumps({'version': system['version'], 'shell_bytes': len(page.encode()), 'app_bytes': len(app),
                  'app_parts': (packed_size + int(part_size) - 1) // int(part_size),
                  'catalog_fields': len(catalog), 'historical_day_rows': meta['rows'],
                  'historical_boiler_samples_in_first_block': len(temperatures),
                  'live_heating_responses': live['optolink']['responses'], 'no_restart': True}))
