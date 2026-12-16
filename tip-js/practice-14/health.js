export async function health(pool, send) {
  try {
    await pool.query('SELECT 1')
    send(200, {
      status: 'ok',
      uptime: Math.floor(process.uptime()),
      memory: process.memoryUsage().rss
    })
  } catch {
    send(503, { status: 'error' })
  }
}
