#include "flight.h"
#include "passenger.h"
#include <iostream>

Flight::Flight(std::string flight_number, std::string airline_operator_name, int max_passengers) :
	flight_number(flight_number), airline_operator_name(airline_operator_name), max_passengers(max_passengers) {}

void Flight::printPassengers() const {
	for (const std::shared_ptr<Passenger> &passenger : passengers) {
		std::cout << passenger->getName() << "\n";
	}
}

int Flight::availableSeats() const {
	// Use static_cast<int> to convert from size_t to int without warnings
	return max_passengers - static_cast<int>(passengers.size());
}

bool Flight::addPassenger(std::shared_ptr<Passenger> passenger) {
	if (availableSeats() <= 0) { return false; }
	passengers.push_back(passenger);
	return true;
}

bool Flight::removePassenger(const std::string& name) {
	for (int i = 0; i < passengers.size(); ++i) {
		if (passengers[i]->getName() == name) {
			passengers.erase(passengers.begin() + i);
			return true;
		}
	}

	return false;
}

std::ostream& operator<<(std::ostream &os, const Flight &flight) {
	os << "Flight " << flight.flight_number << " (" << flight.airline_operator_name << "), "
		<< flight.passengers.size() << "/" << flight.max_passengers << " passengers";
	return os;
}

std::strong_ordering Flight::operator<=>(const Flight &other) const {
	return availableSeats() <=> other.availableSeats();
}

bool Flight::operator==(const Flight &other) const {
	return availableSeats() == other.availableSeats();
}
