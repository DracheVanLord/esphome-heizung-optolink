"""Manual 2.4 device check. No heater writes, formatting, calibration or reset.
Not executed automatically: enter your existing password locally when requested.
"""
import getpass
import http.cookiejar
import json
import sys
import time
import urllib.error
import urllib.parse
import urllib.request

base=sys.argv[1].rstrip('/')
jar=http.cookiejar.CookieJar()
opener=urllib.request.build_opener(urllib.request.HTTPCookieProcessor(jar))
csrf=''

def request(path, data=None, expected=200, origin=None, send_csrf=True, extra=None):
    headers={'Origin':origin or base,'X-Heizungsmonitor':'control'}
    if send_csrf: headers['X-CSRF-Token']=csrf
    headers.update(extra or {})
    req=urllib.request.Request(base+path,headers=headers,data=urllib.parse.urlencode(data).encode() if data is not None else None)
    try:
        with opener.open(req,timeout=20) as r: status,body=r.status,r.read()
    except urllib.error.HTTPError as e: status,body=e.code,e.read()
    assert status==expected,(path,status,expected)
    return json.loads(body) if body else {}

assert request('/api/system')['version'].startswith('2.4.'), 'Only run after installing 2.4'
for route in ['calibrate','oil-rate','codes','codes/save','sd/prepare','sd/confirm','sd/format','sd/diagnose','control/preview','control/apply','schedules/read','schedules/preview','schedules/apply']:
    request('/api/'+route,{},expected=401)
password=getpass.getpass('Administrationspasswort (nur lokale Eingabe): ')
start=request('/api/auth/login',{'password':password},expected=202)
del password
for _ in range(240):
    time.sleep(.5)
    req=urllib.request.Request(base+'/api/auth/finish',data=b'',headers={'Origin':base,'X-Heizungsmonitor':'auth','X-Auth-Attempt':start['attempt']})
    with opener.open(req,timeout=20) as r:
        code=r.status;result=json.load(r)
    if code==200: break
else: raise AssertionError('Password worker timeout')
csrf=result['csrf']
state=request('/api/auth/status');assert state['authenticated']
request('/api/control/preview',{},expected=403,origin='http://untrusted.invalid')
request('/api/control/preview',{},expected=403,send_csrf=False)
valid={'key':'normal_m2','tenths':'200','confirmation':'SIMULIEREN'}
for patch in [{'key':'0x5706'},{'tenths':'201'},{'tenths':'9999'},{'tenths':'NaN'},{'confirmation':''}]:
    request('/api/control/preview',{**valid,**patch},expected=400)
assert request('/api/control/preview',valid)['transmitted'] is False
request('/api/control/apply',valid,expected=423)
request('/api/schedules/apply',{},expected=423)
request('/api/auth/logout',{})
request('/api/control/preview',valid,expected=401)
print('Device session, CSRF, protected POST routes, write lock and logout passed.')
