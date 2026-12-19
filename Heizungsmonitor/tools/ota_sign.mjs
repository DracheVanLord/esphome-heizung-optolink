// Private signing key stays on this Windows account. No network requests.
import {createHash,generateKeyPairSync,createPublicKey,sign,verify} from 'node:crypto';
import {readFileSync,writeFileSync,mkdirSync,existsSync} from 'node:fs';
import {join,basename,dirname} from 'node:path';
const [mode,path,out,checksums]=process.argv.slice(2);
const dir=join(process.env.LOCALAPPDATA,'ESP32-Starter','OTA');
const file=join(dir,'signing-private.pem');
if(mode==='provision'){
  mkdirSync(dir,{recursive:true});
  if(!existsSync(file)){
    const pair=generateKeyPairSync('rsa',{modulusLength:2048});
    writeFileSync(file,pair.privateKey.export({format:'pem',type:'pkcs8'}),{flag:'wx',mode:0o600});
  }
  const pub=createPublicKey(readFileSync(file)).export({type:'spki',format:'der'});
  if(pub.length!==294)throw Error('Unerwartetes Schlüsselformat');
  writeFileSync(path,'#pragma once\n#define HM_USB_BOOTSTRAP\nconstexpr unsigned char localPublicKey[]={'+[...pub].join(',')+'};\n');
}else if(mode==='sign'){
  const image=readFileSync(path);
  if(image.length<65536||image.length>0x1e0000||image[0]!==0xe9||!image.includes('HM-ESP32-KW2-APP-V1')||image.includes('HM-USB-PRIVATE'))throw Error('Nur öffentliche Heizungsmonitor-App zulässig.');
  const hash=createHash('sha256').update(image).digest('hex');
  const sums=readFileSync(checksums||join(dirname(path),'SHA256SUMS.txt'),'utf8');
  if(!sums.split(/\r?\n/).some(line=>line.trim().split(/\s+/).join(' ')===hash+' '+basename(path)))throw Error('Prüfsumme der App stimmt nicht.');
  const key=readFileSync(file);
  const sig=sign('sha256',image,key);
  if(sig.length!==256||!verify('sha256',image,createPublicKey(key),sig))throw Error('Signaturprüfung fehlgeschlagen');
  writeFileSync(out,Buffer.concat([Buffer.from('HMOTA01\n'+hash+sig.toString('hex')),image]),{flag:'wx'});
  console.log('SHA-256',hash);
}else throw Error('Befehl fehlt');
