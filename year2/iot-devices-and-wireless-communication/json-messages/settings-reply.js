const reply = {
  "ref": "a1f3", // msg_id this answers
  "status": "rejected", // applied / rejected
  "cfg_ver": 11, // version active on device
  "code?": "BAD_RANGE", // reason. Only if rejected
  "field?": "schedule[2].day_of_month" // bad field. Only if rejected and a specific field is the cause
}
