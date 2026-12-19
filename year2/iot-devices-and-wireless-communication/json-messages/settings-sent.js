const config = {
  "msg_id": "a1f3", // message ID
  "ts": 1795910400, // sent time (UTC s)
  "cfg_ver": 12, // config version, + 1 check
  "tz": "EET-2EEST,M3.5.0/3,M10.5.0/4", // time zone rule, auto updates
  "max_heat_min": 180, // session limit (10-180)
  "led_green": true, // green LED on/off
  "led_red": true, // red LED on/off
  "ota_auto": true, // install firmware updates automatically
  "skip_above_c?": 5, // skip if warmer (°C). Missing = never skip

  "schedule": [
    // 0-15 entries. Empty = no scheduled heating
    {
      "id": 0, // entry number (0-14)
      "on": true,
      "repeat": "weekly", // weekly / monthly / once
      "time": "07:30", // local time
      "mode": "ready_by", // ready_by / start_at

      "days?": 31, // weekday bitmask. Only if weekly
      "every_n_weeks?": 2, // 1-4. Only if weekly
      "anchor?": "2026-12-07", // first "on" week. Only if every_n_weeks > 1
      "day_of_month?": 31, // 1-31. Only if monthly (short month = last day)
      "date?": "2026-12-24", // one-off date. Only if once

      "hold_min": 30, // keep warm after ready
      "desired_temp": 21.5 // target temperature (°C)
    }
  ]
}
