interface DeviceState {
  temperatureC: number
  lowAlarmC: number
  highAlarmC: number
  updatedAt: string
}


function renderDashboard(state: DeviceState): void {
  document.getElementById("temperature")!.textContent = `${state.temperatureC} °C`

  document.getElementById("low-value")!.textContent = `${state.lowAlarmC} °C`

  document.getElementById("high-value")!.textContent = `${state.highAlarmC} °C`
}


function updateAlarmStatus(state: DeviceState): void {
  const el = document.getElementById("alarm-status")!

  if (state.temperatureC <= state.lowAlarmC) {
    el.textContent = "LOW TEMPERATURE ALARM"
    el.className = "alarm-triggered"
  } else if (state.temperatureC >= state.highAlarmC) {
    el.textContent = "HIGH TEMPERATURE ALARM"
    el.className = "alarm-triggered"
  } else {
    el.textContent = "NORMAL"
    el.className = "alarm-normal"
  }
}


async function loadState(): Promise<void> {
  try {
    const response = await fetch("/api/state")

    if (!response.ok) throw new Error("Failed to load device state.")

    const state = (await response.json()) as DeviceState
    renderDashboard(state)
    updateAlarmStatus(state)
  } catch (error) {
    alert(error)
  }
}

async function simulateReading(): Promise<void> {
  try {
    const response = await fetch("/api/simulate", { method: "POST" })

    if (!response.ok) throw new Error(`HTTP ${response.status}`)

    const state = (await response.json()) as DeviceState

    renderDashboard(state)
    updateAlarmStatus(state)
  } catch (error) {
    alert(error)
  }
}


const button = document.querySelector<HTMLButtonElement>("#refresh")

button!.addEventListener("click", () => {
  void simulateReading()
})

const alarmForm = document.querySelector<HTMLFormElement>("#alarm-form")

alarmForm!.addEventListener("submit", async (event: SubmitEvent) => {
  event.preventDefault()

  const lowInput = document.querySelector<HTMLInputElement>("#low-input")
  const highInput = document.querySelector<HTMLInputElement>("#high-input")

  if (!lowInput || !highInput) return

  const low = Number(lowInput.value)
  const high = Number(highInput.value)

  if (low >= high) {
    alert("Low threshold must be below high threshold.")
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
      alert("error" in result && result.error ? result.error : "Failed to update alarm thresholds.")
      return
    }

    const state = result as DeviceState

    renderDashboard(state)
    updateAlarmStatus(state)
  } catch (error) {
    alert(error)
  }
})

void loadState()
