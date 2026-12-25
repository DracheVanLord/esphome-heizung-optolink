"""Read-only comparison for 1 and 2 December 2026 using two private reference CSVs."""
import csv,datetime,http.client,json,pathlib,struct,time,math,sys
host=sys.argv[1]
out=pathlib.Path(sys.argv[2])
def get(path,kind='json'):
    began=time.monotonic()
    for attempt in range(3):
        c=http.client.HTTPConnection(host,timeout=8)
        try:
            c.request('GET',path,headers={'Connection':'close','Accept-Encoding':'identity'})
            response=c.getresponse();body=response.read();headers=dict(response.getheaders())
            if response.status not in (200,202):raise RuntimeError((path,response.status,body[:180]))
            return response.status,json.loads(body) if kind=='json' else body,headers,time.monotonic()-began
        except (OSError,http.client.HTTPException) as e:
            print('read retry',attempt+1,type(e).__name__,path.split('?')[0],flush=True)
            if attempt==2:raise
            time.sleep(.35)
        finally:c.close()
def ready(day):
    began=time.monotonic();last=-1
    for _ in range(500):
        status,data,_,_=get('/api/archive/meta?day='+str(day))
        if status==200:
            print('ready',day,'rows',data['rows'],'seconds',round(time.monotonic()-began,2),flush=True);return data
        percent=int(data.get('read',0)/max(1,data.get('bytes',1))*100)
        if percent//20!=last:last=percent//20;print('preparing',day,percent,flush=True)
        time.sleep(.75)
    raise RuntimeError('Index not ready within test budget')
def epoch(text):return int(datetime.datetime.fromisoformat(text.replace('Z','+00:00')).timestamp())
start=epoch('2026-12-01T23:00:00Z');end=start+86400
system=get('/api/system')[1];assert system['version'] in ('2.6.0','2.6.1','2.6.2','2.6.3','2.6.4','2.6.5','2.6.6','2.6.7','2.7.0','2.7.1','2.7.2','2.7.3','2.7.5','2.7.6','2.7.7','2.8.0','2.8.1','2.11.1')
results={};daily={};metas={}
for date in ['2026-12-01','2026-12-02']:
    day=epoch(date+'T00:00:00Z');meta=ready(day);metas[day]=meta
    began=time.monotonic();records=[];cursor=0
    while cursor<meta['rows']:
        status,body,headers,_=get(f'/api/archive/raw?day={day}&limit=2048&cursor={cursor}&version={meta["bytes"]}&boot={meta["bootHash"]}','bytes')
        assert status==200 and len(body)%12==0
        next_cursor=int(headers['X-Next-Cursor']);assert len(body)==(next_cursor-cursor)*12
        records.extend((t,meta['keys'][key],value) for t,value,key,flags in struct.iter_unpack('<IfHH',body));cursor=next_cursor
    daily[day]=records
    raw_seconds=time.monotonic()-began
    lookup={(t,key):value for t,key,value in records}
    compared=0
    with (out/(date+'.csv')).open(encoding='utf-8-sig',newline='') as f:
        for r in csv.DictReader(f):
            key=r.get('metric');source=r.get('source')
            if source=='ds18b20':key={'probe_gpio4':'GPIO4','probe_gpio27':'GPIO27'}.get(key)
            elif source=='govee':pass
            elif source=='optolink':key=key[:2]+key[2:].upper()
            elif source=='monitor' and key=='burner_rate_lph':pass
            else:continue
            if key not in meta['keys']:continue
            t=epoch(r['timestamp_utc']);value=struct.unpack('<f',struct.pack('<f',float(r['value'])))[0]
            assert lookup.get((t,key))==value,(date,t,key,lookup.get((t,key)),value);compared+=1
    summary_seconds=0
    for _ in range(2):
        _,summary,_,elapsed=get(f'/api/archive/summary?day={day}&from={start}&until={end}&version={meta["bytes"]}&boot={meta["bootHash"]}')
        summary_seconds=elapsed
    results[day]=summary
    keys=['0x0802','room_temperature'];ids=[meta['keys'].index(k) for k in keys]
    _,bins,_,bin_seconds=get(f'/api/archive/bins?day={day}&from={start}&until={end}&keys='+','.join(map(str,ids))+f'&coarse=0&version={meta["bytes"]}&boot={meta["bootHash"]}')
    for row in bins:
        key=meta['keys'][row[0]];a=max(start,row[1]);b=min(end,row[1]+3600)
        values=[v for t,k,v in records if k==key and a<=t<b]
        assert len(values)==row[2],(key,row[1],len(values),row[2])
        assert math.isclose(sum(values)/len(values),row[5],abs_tol=1e-6),(key,row[1],sum(values)/len(values),row[5])
        assert math.isclose(min(values),row[6],abs_tol=1e-4) and math.isclose(max(values),row[7],abs_tol=1e-4)
    print(date,{'CSV_rows_preserved':compared,'raw_bytes':meta['rows']*12,'raw_seconds':round(raw_seconds,3),'summary_seconds':round(summary_seconds,3),'hour_bins_seconds':round(bin_seconds,3)},flush=True)
all_rows=[r for records in daily.values() for r in records]
for key in ['0x088A','0x08A7','0x7574']:
    unique=sorted({t:v for t,k,v in all_rows if k==key}.items())
    before=[p for p in unique if p[0]<=start];inside=[p for p in unique if start<p[0]<end]
    chosen=([before[-1]] if before else [])+inside
    assert chosen and len(chosen)>1
    assert all(b[1]>=a[1] for a,b in zip(chosen,chosen[1:])),'Fixture contains a reset; verify separately'
    expected=chosen[-1][1]-chosen[0][1]
    groups=[next(r for r in results[day] if r[0]==key) for day in sorted(results)]
    baseline=max((r[1] for r in groups if r[1][0]),default=None)
    actual=0;last=baseline[1] if baseline else None
    for _,_,s in groups:
        if not s[0]:continue
        if last is not None:actual+=max(0,s[2]-last)
        actual+=s[5];last=s[4]
    assert math.isclose(expected,actual,abs_tol=1e-4),(key,expected,actual)
    print('Berlin 02.12.2026',key,'verified delta',round(actual,6),flush=True)
final=get('/api/system')[1]
assert final['boots']==system['boots']
print('no restart; SD ready',final['sd'],'queue',final['queue'],flush=True)
