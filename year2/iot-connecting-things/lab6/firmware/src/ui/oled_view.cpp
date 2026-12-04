#include "oled_view.h"

#include <cstdio>

OledView::OledView()
    : bus_(std::make_shared<PicoI2CBus>(i2cInstance, sdaPin, sclPin, i2cSpeedHz)),
      device_(std::make_shared<PicoI2CDevice>(bus_, i2cAddress)),
      display_(device_, width, height) {}

void OledView::render(const DeviceState& state, alarm_logic::Status status, const ThresholdEditor& editor) {
    char line[20];
    display_.fill(0);
    std::snprintf(line, sizeof(line), "Temp: %.1f C", state.temperatureC);
    display_.text(line, 0, 0);
    std::snprintf(line, sizeof(line), "%c Low:  %.1f C", editor.selected() == Field::Low ? '>' : ' ',
                  state.lowAlarmC);
    display_.text(line, 0, 10);
    std::snprintf(line, sizeof(line), "%c High: %.1f C", editor.selected() == Field::High ? '>' : ' ',
                  state.highAlarmC);
    display_.text(line, 0, 20);
    std::snprintf(line, sizeof(line), "Draft: %.1f C", editor.draftC());
    display_.text(line, 0, 30);
    display_.text(alarm_logic::to_string(status), 0, 40);
    display_.text(editor.message(), 0, 50);
    display_.show();
}
