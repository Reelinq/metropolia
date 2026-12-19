const telemetry = {
  msg_id: "c9d4", // message ID
  ts: 1795910400, // sent time (UTC s)
  cfg_ver: 12, // config version active on device
  state: "preheat", // off / preheat / hold / measuring / fault
  relay: true, // true = heater is on
  ambient_c: -12.5, // outside temperature, read before heating (°C)
  "engine_c?": 8.3, // latest engine temperature (°C)
  "heater_ohm?": 96.41, // latest heater resistance (ohm)
  "measured_ts?": 1795909980, // when those two were measured
  power_w: 548, // heater power now (W)
  energy_wh: 380, // energy used in this session (Wh)
  rssi_dbm: -61, // Wi-Fi signal strength
  "code?": "SENSOR_FAULT", // only if state is fault
}
