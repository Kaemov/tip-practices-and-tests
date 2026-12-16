import { makeServer } from '../practice-13/api.js'
import { connect } from '../practice-13/store.js'
import { logRequest } from './logger.js'
import { health } from './health.js'

const pool = await connect(process.env.DATABASE_URL)
const server = makeServer(pool, async (req, res, send) => {
  logRequest(req, res)
  if (req.method !== 'GET' || req.url !== '/api/health') return false
  await health(pool, send)
  return true
})
server.listen(5505, '0.0.0.0')
process.on('SIGTERM', () => server.close(() => pool.end()))
