const reply = {
  "ref": "b7c2", // msg_id this answers
  "status": "applied", // applied / rejected
  "state": "preheat", // off / preheat / hold / measuring / fault
  "reason?": "user_off", // only if state is off or fault
  "ends_in_min_eta?": 90, // estimated minutes left. Only while preheat / hold / measuring
  "code?": "STALE_COMMAND", // only if rejected
  "field?": "ttl_s" // bad field. Only if rejected with BAD_RANGE
}

// Error codes available: BAD_RANGE, MALFORMED, STALE_COMMAND, NO_VALID_TIME, FAULT_ACTIVE
