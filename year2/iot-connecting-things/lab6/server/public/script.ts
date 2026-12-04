type AlarmStatus = "LOW" | "NORMAL" | "HIGH"

interface DeviceState {
  temperatureC: number | null
  lowAlarmC: number
  highAlarmC: number
  updatedAt: string
  mqttConnected: boolean
  alarmStatus: AlarmStatus | null
  pendingAlarms: { lowAlarmC: number; highAlarmC: number } | null
}

function renderDashboard(state: DeviceState): void {
  document.getElementById("temperature")!.textContent =
    state.temperatureC === null ? "Waiting for a reading" : `${state.temperatureC} °C`

  document.getElementById("low-value")!.textContent = `${state.lowAlarmC} °C`

  document.getElementById("high-value")!.textContent = `${state.highAlarmC} °C`

  document.getElementById("mqtt-status")!.textContent = state.mqttConnected
    ? "MQTT: connected"
    : "MQTT: DISCONNECTED"

  document.getElementById("pending")!.textContent = state.pendingAlarms
    ? `Pending device confirmation: low ${state.pendingAlarms.lowAlarmC} °C, high ${state.pendingAlarms.highAlarmC} °C`
    : ""
}

function updateAlarmStatus(state: DeviceState): void {
  const el = document.getElementById("alarm-status")!

  if (state.alarmStatus === "LOW") {
    el.textContent = "LOW TEMPERATURE ALARM"
    el.className = "alarm-triggered"
  } else if (state.alarmStatus === "HIGH") {
    el.textContent = "HIGH TEMPERATURE ALARM"
    el.className = "alarm-triggered"
  } else if (state.alarmStatus === "NORMAL") {
    el.textContent = "NORMAL"
    el.className = "alarm-normal"
  } else {
    el.textContent = "Waiting for device status"
    el.className = ""
  }
}

function showError(text: string): void {
  document.getElementById("error-message")!.textContent = text
}

async function loadState(): Promise<void> {
  try {
    const response = await fetch("/api/state")

    if (!response.ok) throw new Error(`HTTP ${response.status}`)

    const state = (await response.json()) as DeviceState
    renderDashboard(state)
    updateAlarmStatus(state)
  } catch (error) {
    document.getElementById("mqtt-status")!.textContent = `Server unreachable (${error})`
  }
}

const button = document.querySelector<HTMLButtonElement>("#refresh")

button!.addEventListener("click", () => {
  void loadState()
})

const alarmForm = document.querySelector<HTMLFormElement>("#alarm-form")

alarmForm!.addEventListener("submit", async (event: SubmitEvent) => {
  event.preventDefault()

  showError("")

  const lowInput = document.querySelector<HTMLInputElement>("#low-input")
  const highInput = document.querySelector<HTMLInputElement>("#high-input")

  if (!lowInput || !highInput) return

  const low = Number(lowInput.value)
  const high = Number(highInput.value)

  if (low >= high) {
    showError("Low threshold must be below high threshold.")
    return
  }

  try {
    const response = await fetch("/api/alarms", {
      method: "PUT",
      headers: {
        "Content-Type": "application/json",
      },
      body: JSON.stringify({
        lowAlarmC: low,
        highAlarmC: high,
      }),
    })

    const result = (await response.json()) as DeviceState | { error?: string }

    if (!response.ok) {
      showError(
        "error" in result && result.error
          ? result.error
          : `Request failed (HTTP ${response.status})`,
      )
      return
    }

    const state = result as DeviceState

    renderDashboard(state)
    updateAlarmStatus(state)
  } catch (error) {
    showError(`Request failed: ${error}`)
  }
})

setInterval(() => {
  void loadState()
}, 3000)

void loadState()
