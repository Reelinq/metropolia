
import express, { type Request, type Response } from 'express';

const app = express();
const PORT = 3000;

app.use(express.json());

interface DeviceState {
  temperatureC: number;
  lowAlarmC: number;
  highAlarmC: number;
  updatedAt: string;
}

const state: DeviceState = {
  temperatureC: 23.4,
  lowAlarmC: 15.0,
  highAlarmC: 30.0,
  updatedAt: new Date().toISOString()
};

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

  state.lowAlarmC = lowAlarmC;
  state.highAlarmC = highAlarmC;
  state.updatedAt = new Date().toISOString();

  res.json(state);
});

app.post('/api/simulate', (_req: Request, res: Response) => {
  state.temperatureC = Number(
    (10 + Math.random() * 30).toFixed(1)
  );

  state.updatedAt = new Date().toISOString();

  res.json(state);
});

app.get('/health', (_req: Request, res: Response) => {
  res.json({ status: 'ok' });
});

app.listen(PORT, () => {
  console.log(`Server: http://localhost:${PORT}`);
});
