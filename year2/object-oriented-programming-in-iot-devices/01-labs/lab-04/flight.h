#pragma once

#include <string>
#include <vector>
#include <memory>
#include <compare>
#include <iostream>

class Passenger;

class Flight {
	public:
		Flight(std::string flight_number, std::string airline_operator_name, int max_passengers);

		void printPassengers() const;
		int availableSeats() const;

		bool addPassenger(std::shared_ptr<Passenger> passenger);
		bool removePassenger(const std::string &name);

		friend std::ostream& operator<<(std::ostream &os, const Flight &flight);
		std::strong_ordering operator<=>(const Flight &other) const;
		bool operator==(const Flight &other) const;

	private:
		std::string flight_number, airline_operator_name;
		int max_passengers;
		std::vector<std::shared_ptr<Passenger>> passengers;
};
