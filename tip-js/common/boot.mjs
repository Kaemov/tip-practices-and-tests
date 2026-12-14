const mode = new URLSearchParams(location.search).get('mode');
if (mode === 'storage') await import('../practice-04/storage-app.mjs');
if (mode === 'api') await import('../practice-06/api-app.mjs');
if (mode === 'react' || mode === 'async') {
  const { boot } = await import('../practice-07/react-app.mjs');
  boot(mode);
}
