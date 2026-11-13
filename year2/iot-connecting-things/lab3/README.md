# IoT Temperature Monitor

A temperature dashboard connected to a backend and an MQTT broker. The Express server receives telemetry from a simulated device, sends it alarm requests and serves the HTTP/JSON API that the browser polls. There is still no Pico W or database.

### Requirements
npm and Node.js 22.18 or newer (the server runs directly from `server.ts`). Check it with `node --version`.

The Mosquitto broker and its clients (`mosquitto_pub`) must be installed and running on `127.0.0.1:1883` before the server and device start. Run it either as a service (`sudo systemctl start mosquitto`) or in a terminal (`mosquitto -v`), not both.

### Install
```
npm install
```

### Run

| Command | What it does |
|---|---|
| `npm start` | Runs the Express server, which connects to the broker and serves the API. |
| `npm run device` | Runs the simulated device, which publishes a random temperature every 3 seconds and applies alarm requests. |
| `npm run dev:api` | Runs the backend and restarts it when `server.ts` changes. |
| `npm run dev:web` | Runs the frontend with Vite. |
| `npm run dev` | Runs `dev:api` and `dev:web` together. |

Start the broker, then run `npm run dev` in one terminal and `npm run device` in another, and open the address that Vite prints.

## Test Results

Tested with `curl`, `mosquitto_pub` and the browser.

| Test | Result |
|---|---|
| Start broker, Express and device | Express printed `MQTT connected`, and the device printed a new reading every 3 seconds |
| Open the dashboard | The design is unchanged, and the temperature changes every 3 seconds |
| `GET /api/state` | HTTP 200 with temperature, alarm status, confirmed thresholds, MQTT status and `pendingAlarms` |
| Valid `PUT /api/alarms` with `{"lowAlarmC":20,"highAlarmC":28}` | HTTP 202 with `pendingAlarms` set. After the device confirmed, `GET /api/state` showed 20 and 28 and `pendingAlarms` null |
| Invalid `PUT /api/alarms` with `{"lowAlarmC":40,"highAlarmC":20}` | HTTP 400, `{"error":"Low threshold must be below high threshold"}`, thresholds unchanged |
| Malformed telemetry `{broken` | Server kept running, printed `Invalid JSON on telemetry`, last valid reading remained |
| Device stopped, then `PUT /api/alarms` with `{"lowAlarmC":18,"highAlarmC":32}` | HTTP 202, `{"temperatureC":23.4,"lowAlarmC":15,"highAlarmC":30,"updatedAt":"2026-11-12T16:51:24.197Z","mqttConnected":true,"alarmStatus":null,"pendingAlarms":{"lowAlarmC":18,"highAlarmC":32}}`. Confirmed thresholds unchanged |
| Broker stopped, then `PUT /api/alarms` | HTTP 503, `{"error":"MQTT broker is disconnected"}`, and the dashboard showed `MQTT: DISCONNECTED` |
| Two browsers open | Both showed the same values within 3 seconds of a change |

The pending state is very brief while the device runs, so it was observed by stopping the device first.

## Design Notes

### Broker and backend roles
The difference between MQTT broker and Express backend is that broker only routes messages by topic and does not understand them, while the Express backend validates messages, keeps the device state and serves the API.

### HTTP between browser and server
The browser uses HTTP because browsers cannot use plain MQTT, and the backend is the right place to validate input and control access.

### Topics instead of URL paths
The difference between an MQTT topic and an HTTP URL path is that a topic is only a routing label that delivers a message to whoever is subscribed, so the device and the backend never need to know each other and no response is expected. A URL path identifies a resource on one server and returns a response.

### QoS 1 and alarm changes
QoS 1 makes the sender resend a message until the receiver confirms it, but that confirmation only proves the broker received the alarm request, not that the device applied it.

### Waiting for `alarms/reported`
The backend changes the confirmed thresholds only when `alarms/reported` arrives, because `alarms/set` is just a request that the device may miss or reject, so only the device's own report proves the change was applied.

### Connection status and timestamps
The dashboard shows the MQTT connection status because an old value looks current on screen even if the connection has stopped. It only shows the server's connection to the broker, not whether the device is alive, so a timestamp of the last reading would show that better.

### Duplicate telemetry
If the same telemetry message arrived twice, nothing harmful would happen, because the handler only overwrites the state with the same values. Storing a history or counting events would need message IDs or timestamps to detect the duplicate.

### Device calculation of `alarmStatus`
The device calculates `alarmStatus` because it applies the thresholds and sees the real temperature, so it is the single source of truth. If the browser and server calculated their own status, it could disagree with the device, for example while a new threshold is still pending.
