"""Read-only, repeatable HTTP measurements. Private output outside the checkout."""
import argparse, datetime, hashlib, http.client, json, pathlib, statistics, time
p=argparse.ArgumentParser()
p.add_argument('host')
p.add_argument('output',type=pathlib.Path)
p.add_argument('--date',required=True)
p.add_argument('--runs',type=int,default=5)
p.add_argument('--compare',type=pathlib.Path)
p.add_argument('--large',action='store_true')
p.add_argument('--direct-only',action='store_true')
args=p.parse_args()
day=int(datetime.datetime.fromisoformat(args.date).replace(tzinfo=datetime.timezone.utc).timestamp())
url='/api/export?date='+args.date
results=[]
def fetch(path,headers=None):
    c=http.client.HTTPConnection(args.host,timeout=60)
    start=time.perf_counter()
    try:
        c.request('GET',path,headers={'Connection':'close',**(headers or {})})
        r=c.getresponse()
        first=r.read(1)
        ttfb=time.perf_counter()-start
        body=first+r.read()
        if r.status not in (200,206):raise ValueError((r.status,body[:64]))
        return body,ttfb,r.status
    finally:c.close()
def record(op,i,path,headers=None):
    start=time.perf_counter()
    row=dict(op=op,run=i)
    try:
        body,first,status=fetch(path,headers)
        row.update(ms=(time.perf_counter()-start)*1000,ttfb=first*1000,size=len(body),sha=hashlib.sha256(body).hexdigest(),status=status)
        if op=='file':
            assert body.startswith((b'timestamp_utc,',args.date.encode())) and body.endswith(b'\n')

        if op=='days':assert any(k[0]==day for k in json.loads(body))
        if op=='status':row['system']=json.loads(body)
        if args.compare and op not in ('status','days','io'):
            assert row['sha']==ref.get(op,ref.get('sliced') if op=='file' else None), 'payload mismatch'
        if op=='file' and not i:args.output.with_suffix('.csv').write_bytes(body)
        if op=='io':row['io']=json.loads(body)
    except Exception as e:row['error']=repr(e)
    results.append(row)
    args.output.write_text(json.dumps(results,indent=2))
    print(op,i,row.get('error',round(row.get('ms',0),2)),row.get('size'),flush=True)
ref={r['op']:r['sha'] for r in json.loads(args.compare.read_text()) if 'error' not in r} if args.compare else {}
for i in range(args.runs):
    record('status',i,'/api/status')
    record('days',i,f'/api/sd/days?first={day}&days=1')
    record('head',i,url+'&offset=0&bytes=4096')
    record('seek',i,url+'&offset='+str(1000000 if args.large else 20000)+'&bytes=4096')
    record('file',i,url)
    if args.large and not args.direct_only and (not args.compare or 'sliced' in ref):
        start=time.perf_counter()
        out=bytearray()
        try:
            n=dict(json.loads(fetch(f'/api/sd/days?first={day}&days=1')[0]))[day]
            for at in range(0,n,8192):
                count=min(8192,n-at)
                for attempt in range(4):
                    try:
                        chunk=fetch(url+f'&offset={at}&bytes={count}')[0]
                        assert len(chunk)==count
                        break
                    except Exception:
                        if attempt==3:raise
                out.extend(chunk)
                time.sleep(.01)
            digest=hashlib.sha256(out).hexdigest()
            if args.compare:assert digest==ref['sliced']
            if not i:args.output.with_suffix('.csv').write_bytes(out)
            row=dict(op='sliced',run=i,ms=(time.perf_counter()-start)*1000,size=len(out),sha=digest)
        except Exception as e:row=dict(op='sliced',run=i,error=repr(e),size=len(out))
        results.append(row)
        args.output.write_text(json.dumps(results,indent=2))
        print(row,flush=True)
    if args.compare:record('io',i,'/api/io')
for op in sorted({r['op'] for r in results}):
    values=sorted(r['ms'] for r in results if r['op']==op and 'error' not in r)
    if values:print(op,len(values),'median/p95 ms',round(statistics.median(values),2),round(values[int(.95*(len(values)-1)+.9999)],2))
