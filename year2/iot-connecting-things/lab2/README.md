# IoT Temperature Monitor

A temperature dashboard connected to a backend. The Express server holds the shared state and serves the page, the browser reads and changes the state through an HTTP/JSON API, and the temperature is still simulated, with no Pico W, MQTT or database.

### Requirements
npm and Node.js (a recent LTS version, 22.18 or newer, because the server is run directly from `server.ts`). Check it with `node --version`.

### Install
```
npm install
```

### Run
The project has four scripts for starting it:

| Command | What it does |
|---|---|
| `npm run dev:api` | Runs the frontend. Restarts automatically when `server.ts` changes. |
| `npm run dev:web` | Runs the backend. |
| `npm run dev` | Runs `dev:api` and `dev:web` together, with blue (api) and green (web) log prefixes. |

For normal use run `npm run dev` and open the address that Vite prints in a browser. For testing only the endpoints with `npm run dev:web` or `npm run dev:api` is enough.

## Test Results

The API was tested with `curl` against the running server.

| Test | Result |
|---|---|
| `GET /health` | HTTP 200, `{"status":"ok"}` |
| `GET /api/state` | HTTP 200, `{"temperatureC":23.4,"lowAlarmC":15,"highAlarmC":30,"updatedAt":"2026-10-29T21:59:14.005Z"}` |
| Valid `PUT /api/alarms` with `{"lowAlarmC":18,"highAlarmC":32}` | HTTP 200, `{"temperatureC": 23.4,"lowAlarmC": 15,"highAlarmC": 20,"updatedAt": "2026-10-29T22:39:30.729Z"}` following `GET /api/state` returned the same values |
| Invalid `PUT /api/alarms` with `{"lowAlarmC":35,"highAlarmC":20}` | HTTP 400, `{"error":"Low threshold must be below high threshold"}`, old limits unchanged |
| `POST /api/simulate` | HTTP 200, `{"temperatureC": 31.2,"lowAlarmC": 15,"highAlarmC": 20,"updatedAt": "2026-10-29T22:56:55.337Z"}` |

## Design Notes

### Shared state on the server
Sharing state through a server solves the problem of every browser tab keeping its own separate copy of the settings, which is lost on reload and invisible to other clients, because with one server-owned state all browsers and later the Pico W agree on the same values.

### Validation on the backend
The backend must check the alarm thresholds because the form check is only a convenience and requests can also be sent with `curl`, edited JavaScript or other clients, so the server has to reject invalid values itself and keep the old state unchanged.18 and 32 stayed

### GET, PUT and POST endpoints
`GET /api/state` only reads the current state, `PUT /api/alarms` sets new alarm thresholds after validating them, and `POST /api/simulate` makes the server generate and store a new random temperature.

### Checking `response.ok` and using `await response.json()`
`fetch()` does not throw on HTTP errors like 400, so `response.ok` is needed to detect them and avoid showing a false success, while `response.json()` returns a Promise, so `await` is needed to get the actual data.

### Tabs showing different temperatures
Two tabs can show different temperatures because each tab only shows a snapshot from its last request and the server does not push updates, so a tab stays outdated until it asks the server again.

### HTTP 200 and the Pico W
HTTP 200 only proves that the server accepted and stored the new thresholds, not that the Pico W applied them, because the device could be offline or fail to apply them and would need to send a confirmation back.

### Server restart
When Node.js restarts the values reset to the initial ones because the state lives only in server memory, but it could be preserved by saving it to a file or a database such as SQLite and loading it on startup.
