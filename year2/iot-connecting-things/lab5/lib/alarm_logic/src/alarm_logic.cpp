#include <alarm_logic/alarm_logic.hpp>

namespace alarm_logic {

Status evaluate(float temperatureC, float lowC, float highC) {

	if (temperatureC <= lowC) {
		return Status::Low;
	}

	if (temperatureC >= highC) {
		return Status::High;
	}

	return Status::Normal;
}

const char* to_string(Status status) {

	switch (status) {
		case Status::Low:
			return "LOW";

		case Status::Normal:
			return "NORMAL";

		case Status::High:
			return "HIGH";
	}

	return "UNKNOWN";
}

} // namespace alarm_logic
