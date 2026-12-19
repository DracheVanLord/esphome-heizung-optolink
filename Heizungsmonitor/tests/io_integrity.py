"""Read-only hardware check for a closed UTC day with a known local CSV."""
import csv, datetime, http.client, json, pathlib, struct, sys, time, math, statistics
host, date, path, key = sys.argv[1:]
raw = pathlib.Path(path).read_bytes()
day = int(datetime.datetime.fromisoformat(date+'T00:00:00+00:00').timestamp())
url = '/api/export?date='+date
def read(target, span=None, code=200, drop=False):
    c = http.client.HTTPConnection(host, timeout=15)
    try:
        c.request('GET', target, headers={'Range':'bytes='+span} if span else {})
        r = c.getresponse()
        assert r.status == code, (target, r.status)
        if drop:
            r.read(128)
            return
        return r.read()
    finally:
        c.close()

read(url, str(len(raw))+'-',416)
assert read(url,'-128',206)==raw[-128:]
read(url,drop=True)
time.sleep(1)
a = read(url,'0-131071',206)
c = http.client.HTTPConnection(host,timeout=30)
c.request('GET', url, headers={'Range':'bytes=131072-'})
r = c.getresponse()
assert r.status==206
assert r.getheader('Content-Range')==f'bytes 131072-{len(raw)-1}/{len(raw)}'
assert json.loads(read('/api/status'))['uptime']>0
assert a+r.read()==raw
c.close()
print('resume, 416, suffix, disconnect and concurrent status OK')
samples = []
for row in csv.reader(raw.decode().splitlines()):
    if len(row)==5 and row[2]==key:
        samples.append((int(datetime.datetime.fromisoformat(row[0].replace('Z','+00:00')).timestamp()),float(row[3])))
assert samples
H=(samples[-1][0]-day)//3600
for mode in ['hour','day']:
    elapsed=[]
    for i in range(7):
        start=time.perf_counter()
        m=json.loads(read('/api/archive/meta?day='+str(day)))
        k=m['keys'].index(key)
        query=f'day={day}&version={m["bytes"]}&boot={m["bootHash"]}&keys={k}'
        if mode=='hour':
            lo,hi=m['hours'][H]
            data=bytearray()
            for cur in range(lo,hi,2048):
                data.extend(read(f'/api/archive/raw?{query}&cursor={cur}&stop={hi}&limit=2048'))
            elapsed.append(1000*(time.perf_counter()-start))
            points=[(t,v) for t,v,j,f in struct.iter_unpack('<IfHH',data) if (t-day)//3600==H and j==k]
            ref=[p for p in samples if (p[0]-day)//3600==H]
            assert len(points)==len(ref) and all(t==u and math.isclose(x,y,abs_tol=1e-4) for (t,x),(u,y) in zip(points,ref))
        else:
            bins=json.loads(read(f'/api/archive/bins?{query}&from={day}&until={day+86400}&coarse=1'))
            elapsed.append(1000*(time.perf_counter()-start))
            assert sum(b[2] for b in bins)==len(samples)
            assert math.isclose(sum(b[2]*b[5] for b in bins)/len(samples),statistics.mean(v for _,v in samples),abs_tol=1e-4)
    print(mode,'ms',elapsed,'median',statistics.median(elapsed),'p95',max(elapsed))
