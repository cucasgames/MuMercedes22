// Worker: busca, guarda em Cache Storage e decodifica fora da linha principal.
const cache = 'mu-poc-v1';
async function load(url) {
  // Fora do localhost e sem HTTPS (rede da casa) o navegador não oferece o Cache Storage: vale o cache comum dele.
  if (!self.caches) { const r = await fetch(url, { cache: 'force-cache' }); if (!r.ok) throw new Error(`${r.status} ${url}`); return { bytes: await r.arrayBuffer(), hit: false }; }
  const c = await caches.open(cache); let r = await c.match(url), hit = !!r;
  if (!r) { r = await fetch(url); if (!r.ok) throw new Error(`${r.status} ${url}`); await c.put(url, r.clone()); }
  return { bytes: await r.arrayBuffer(), hit };
}
onmessage = async ({ data: { id, url, jpeg, size } }) => {
  try {
    const { bytes, hit } = await load(url);
    if (!jpeg) return postMessage({ id, bytes, hit }, [bytes]);
    // OZJ: 24 bytes repetidos e um JPEG comum.
    const bmp = await createImageBitmap(new Blob([bytes.slice(24)], { type: 'image/jpeg' }), { colorSpaceConversion: 'none' });
    const w = size || bmp.width, h = size || bmp.height, g = new OffscreenCanvas(w, h).getContext('2d'); g.drawImage(bmp, 0, 0, w, h);
    const px = g.getImageData(0, 0, w, h).data.buffer;
    postMessage({ id, bytes: px, w: bmp.width, h: bmp.height, hit }, [px]);
  } catch (e) { postMessage({ id, error: String(e) }); }
};
