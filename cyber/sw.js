// Network first, with an offline copy of this dated edition only.
const edition='dd-cyber-2026-12-12-v2';
const page=new URL('./',self.location.href).href;
const assets=['./','manifest.webmanifest','/assets/fonts/geist-latin-wght-normal.woff2','/assets/images/icon.svg','/assets/images/icon-192.png','/assets/images/icon-512.png','/assets/images/apple-touch-icon.png'].map(path=>new URL(path,page).href);
self.addEventListener('install',e=>e.waitUntil(caches.open(edition).then(c=>c.addAll(assets)).then(()=>self.skipWaiting())));
self.addEventListener('activate',e=>e.waitUntil((async()=>{
 for(const k of await caches.keys())if(k.startsWith('dd-cyber-')&&k!==edition)await caches.delete(k);
 await self.clients.claim();
})()));
self.addEventListener('fetch',event=>{
 const req=event.request;
 if(req.method!=='GET'||!assets.includes(req.url))return;
 event.respondWith((async()=>{
  const cache=await caches.open(edition);
  try{
   const response=await fetch(req);
   if(response.ok&&!response.redirected)await cache.put(req,response.clone()).catch(()=>{});
   return response;
  }catch{ return (await cache.match(req))||Response.error() }
 })());
});
