// Filled by embed_dashboard.py. All content is served by this ESP, offline.
(async()=>{
  window.dashboardLoading=true;
  const whole=new AbortController(),deadline=setTimeout(()=>whole.abort(),60000);
  const version='__APP_HASH__',partBytes=__PART_BYTES__;
  const compressed=typeof DecompressionStream==='function';
  const size=compressed?__APP_GZIP_BYTES__:__APP_BYTES__;
  const output=new Uint8Array(size);
  try{
    for(let offset=0,part=0;offset<size;part++){
      const count=Math.min(partBytes,size-offset);
      let bytes;
      for(let attempt=0;;attempt++){
        whole.signal.throwIfAborted();
        const request=new AbortController(),stop=()=>request.abort();
        whole.signal.addEventListener('abort',stop,{once:true});
        const timer=setTimeout(()=>request.abort(),8000);
        try{
          const response=await fetch('/assets/dashboard?v='+version+'&format='+(compressed?'gzip':'raw')+'&part='+part,
            {cache:attempt?'reload':'force-cache',signal:request.signal});
          if(!response.ok)throw Object.assign(Error('Ansicht konnte nicht geladen werden'),{status:response.status});
          bytes=new Uint8Array(await response.arrayBuffer());
          if(bytes.length!==count)throw Error('Ansicht unvollständig geladen');
          break;
        }catch(error){
          whole.signal.throwIfAborted();
          if(attempt>=2||error.status>=400&&error.status<500)throw error;
        }finally{clearTimeout(timer);whole.signal.removeEventListener('abort',stop);}
      }
      output.set(bytes,offset);offset+=count;
      const status=document.getElementById('status');
      if(status)status.textContent='Ansicht wird geladen · '+Math.round(offset/size*100)+' %';
    }
    const raw=compressed?await new Response(new Blob([output]).stream().pipeThrough(new DecompressionStream('gzip'))).arrayBuffer():output;
    whole.signal.throwIfAborted();
    const markup=new TextDecoder('utf-8',{fatal:true}).decode(raw);
    // This is the compiled, same-origin page, never user-provided HTML. Parse
    // it once so the maintained inline script executes with its usual scope.
    document.open();document.write(markup);document.close();
    if(!window.dashboardReady)throw Error('Ansicht konnte nicht gestartet werden');
  }catch{
    const badge=document.getElementById('connection-badge'),status=document.getElementById('status');
    if(badge){badge.textContent='LADEFEHLER';badge.className='badge offline';}
    if(status){
      status.textContent='Die Ansicht konnte nicht vollständig geladen werden. Bitte neu laden. ';
      const retry=document.createElement('button');retry.type='button';retry.textContent='Neu laden';
      retry.onclick=()=>location.reload();status.append(retry);
    }
  }finally{clearTimeout(deadline);window.dashboardLoading=false;}
})();
