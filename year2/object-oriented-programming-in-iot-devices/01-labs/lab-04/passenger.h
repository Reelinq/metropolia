#pragma once

#include <string>
#include <vector>
#include <memory>
#include <compare>

class Flight;

class Passenger {
	public:
		Passenger(std::string first_name, std::string last_name, int num_bags);

		std::string getName() const;
		void printInfo() const;

		void addFlight(std::shared_ptr<Flight> flight);

		std::strong_ordering operator<=>(const Passenger &other) const;
		bool operator==(const Passenger &other) const;

	private:
		std::string first_name, last_name;
		int num_bags;
		std::vector<std::weak_ptr<Flight>> flights;
};
