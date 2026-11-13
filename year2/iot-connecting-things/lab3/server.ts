
import express, { type Request, type Response } from 'express';
import mqtt from 'mqtt';

const app = express();
const PORT = 3000;
const MQTT_URL = 'mqtt://localhost:1883';

const TOPIC_TELEMETRY = 'iot/pico1/telemetry';
const TOPIC_REPORTED = 'iot/pico1/alarms/reported';

app.use(express.json());

interface DeviceState {
  temperatureC: number | null;
  lowAlarmC: number;
  highAlarmC: number;
  updatedAt: string;
  mqttConnected: boolean;
  alarmStatus: string | null;
  pendingAlarms: { lowAlarmC: number; highAlarmC: number } | null;
}

const state: DeviceState = {
  temperatureC: null,
  lowAlarmC: 15.0,
  highAlarmC: 30.0,
  updatedAt: new Date().toISOString(),
  mqttConnected: false,
  alarmStatus: null,
  pendingAlarms: null
};

const client = mqtt.connect(MQTT_URL);

client.on('connect', () => {
  console.log('MQTT connected');
  state.mqttConnected = true;
  client.subscribe([TOPIC_TELEMETRY, TOPIC_REPORTED]);
});

client.on('close', () => {
  console.log('MQTT disconnected');
  state.mqttConnected = false;
});

client.on('error', (err) => {
  console.error('MQTT error:', err);
});

client.on('message', (topic, payload) => {
  if (topic !== TOPIC_TELEMETRY) return;

  let msg: any;
  try {
    msg = JSON.parse(payload.toString());
  } catch {
    console.warn('Invalid JSON on telemetry');
    return;
  }

  if (!Number.isFinite(msg?.temperatureC)) {
    console.warn('Invalid temperatureC on telemetry:', msg?.temperatureC);
    return;
  }

  if (!['LOW', 'NORMAL', 'HIGH'].includes(msg.alarmStatus)) {
    console.warn('Invalid alarmStatus on telemetry:', msg.alarmStatus);
    return;
  }

  state.temperatureC = msg.temperatureC;
  state.alarmStatus = msg.alarmStatus;
  state.updatedAt = new Date().toISOString();
});

client.on('message', (topic, payload) => {
  if (topic !== TOPIC_REPORTED) return;

  let msg: any;
  try {
    msg = JSON.parse(payload.toString());
  } catch {
    console.warn('Invalid JSON on alarms/reported');
    return;
  }

  if (!Number.isFinite(msg?.lowAlarmC) || !Number.isFinite(msg?.highAlarmC)) {
    console.warn('Invalid thresholds on alarms/reported:', msg);
    return;
  }

  state.lowAlarmC = msg.lowAlarmC;
  state.highAlarmC = msg.highAlarmC;
  state.updatedAt = new Date().toISOString();

  if (
    state.pendingAlarms &&
    state.pendingAlarms.lowAlarmC === msg.lowAlarmC &&
    state.pendingAlarms.highAlarmC === msg.highAlarmC
  ) {
    state.pendingAlarms = null;
  }
});

app.get('/api/state', (_req: Request, res: Response) => {
  res.json(state);
});

app.put('/api/alarms', (req: Request, res: Response) => {
  const { lowAlarmC, highAlarmC } = req.body;

  if (lowAlarmC >= highAlarmC) {
    res.status(400).json({
      error: 'Low threshold must be below high threshold'
    });
    return;
  }

  if (typeof lowAlarmC !== 'number' || typeof highAlarmC !== 'number') {
    res.status(400).json({
      error: 'Both low and high thresholds must be numbers'
    });
    return;
  }

  if (!state.mqttConnected) {
    res.status(503).json({ error: 'MQTT broker is disconnected' });
    return;
  }

  const requested = { lowAlarmC, highAlarmC };

  client.publish(
    'iot/pico1/alarms/set',
    JSON.stringify(requested),
    { qos: 1 },
    (err) => {
      if (err) {
        console.error('Publish failed:', err.message);
        res.status(500).json({ error: 'Failed to publish alarm request' });
        return;
      }
      state.pendingAlarms = requested;
      res.status(202).json(state);
    }
  );
});

app.get('/health', (_req: Request, res: Response) => {
  res.json({ status: 'ok' });
});

app.listen(PORT, () => {
  console.log(`Server: http://localhost:${PORT}`);
});
