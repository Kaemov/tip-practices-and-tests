export function logRequest(req, res) {
  res.on('finish', () => {
    const entry = {
      time: new Date().toISOString(),
      method: req.method,
      path: req.url.split('?')[0],
      status: res.statusCode
    }
    process.stdout.write(JSON.stringify(entry) + '\n')
  })
}
