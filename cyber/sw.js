// Hack Attack Track is retired. This worker clears its saved copy from visitors' devices, removes itself and reloads the page.
self.addEventListener('install',()=>self.skipWaiting());
self.addEventListener('activate',e=>e.waitUntil((async()=>{
  for(const k of await caches.keys()) if(k.startsWith('dd-cyber-')) await caches.delete(k);
  await self.registration.unregister();
  for(const c of await self.clients.matchAll({type:'window'})) c.navigate(c.url).catch(()=>{});
})()));
