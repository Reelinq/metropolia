#include "passenger.h"
#include "flight.h"
#include <iostream>

Passenger::Passenger(std::string first_name, std::string last_name, int num_bags) :
	first_name(std::move(first_name)), last_name(std::move(last_name)), num_bags(num_bags) {}

std::string Passenger::getName() const {
	return first_name + " " + last_name;
}

void Passenger::printInfo() const {
	std::cout << getName() << ", " << num_bags << " bag(s)\n";
	std::cout << "Flights:\n";
	for (const std::weak_ptr<Flight> &weak_flight : flights) {
		if (std::shared_ptr<Flight> flight = weak_flight.lock()) {
			std::cout << "  " << *flight << "\n";
		}
	}
}

void Passenger::addFlight(std::shared_ptr<Flight> flight) {
	flights.push_back(std::move(flight));
}

std::strong_ordering Passenger::operator<=>(const Passenger &other) const {
	std::strong_ordering cmp = last_name <=> other.last_name;
	if (cmp != 0) { return cmp; }
	return first_name <=> other.first_name;
}

bool Passenger::operator==(const Passenger &other) const {
	return last_name == other.last_name && first_name == other.first_name;
}
