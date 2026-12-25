"""Route inventory regression check; complements, does not replace device HTTP tests."""
from pathlib import Path
import re

src = Path(__file__).resolve().parents[1] / 'src'
routes = set()
for file in src.glob('*'):
    if file.suffix not in ('.h', '.cpp'):
        continue
    for path in re.findall(r'\.on\("([^"]+)",\s*HTTP_POST', file.read_text(encoding='utf-8')):
        routes.add(path)
expected = {'/api/tank','/api/ota/start','/api/ota/data','/api/ota/finish','/api/ota/cancel','/api/auth/login', '/api/auth/change', '/api/auth/finish', '/api/auth/logout',
            '/api/calibrate', '/api/oil-rate', '/api/codes', '/api/codes/save',
            '/api/control/preview', '/api/control/apply', '/api/schedules/read',
            '/api/schedules/preview', '/api/schedules/apply', '/api/sd/prepare',
            '/api/sd/confirm', '/api/sd/format', '/api/sd/diagnose'}
assert routes == expected, ('Review authentication for changed POST routes', routes ^ expected)
assert 'if(!adminAuthorized(server))return false;' in (src/'operations.h').read_text(encoding='utf-8')
assert 'return adminAuthorized(server)' in (src/'control_api.h').read_text(encoding='utf-8')
assert 'if (!adminAuthorized(web))return false;' in (src/'sd_format.h').read_text(encoding='utf-8')
combined = '\n'.join(p.read_text(encoding='utf-8') for p in src.glob('*.h'))
assert 'X-Maintenance-Key' not in combined
assert 'Serial2.write' not in (src/'control_api.h').read_text(encoding='utf-8')
assert 'Serial2.write' not in (src/'schedule_api.h').read_text(encoding='utf-8')
assert 'prefs.clear(' not in combined
assert 'realControlWritesEnabled = false' in combined
print('22 POST routes inventoried; settings/SD/control session guards and USB-only recovery reviewed.')
