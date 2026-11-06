# IoT Temperature Monitor

A simulated temperature dashboard (Exercise 1). Data is generated in the browser, one simple HTML file, there is no connection to the Pico W.

## Design Notes

### Temperature stored as a number
The temperature is stored as a number instead of a string containing "°C" because numbers can be compared against the alarm limits, while the unit is only added as text when displaying, which makes the code simpler.

### Changing data vs. rendering
Changing `deviceState.temperatureC` only updates the stored data, while calling `renderDashboard()` writes that data to the webpage, so without the call the page keeps showing the old value.

### Low threshold must be smaller than high threshold
The low threshold must be smaller than the high threshold because otherwise the normal range would be empty or inverted, and every reading would trigger an alarm.

### Apply button and the physical device
Clicking Apply does not change anything on a physical device because the code only updates the `deviceState` object in the browser and sends nothing to the Pico W.

### Components needed for webpage and Pico W to agree on alarm limits
For the webpage and Pico W to agree on the alarm limits, a network link (HTTP server or MQTT broker), Pico W firmware that receives and stores the limits, and webpage code that sends and fetches them are required.
