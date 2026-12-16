import { connect } from './store.js'
import { makeServer } from './api.js'

const pool = await connect(process.env.DATABASE_URL)
makeServer(pool).listen(5505, '127.0.0.1')
