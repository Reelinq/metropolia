#include "flight.h"
#include "passenger.h"

#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

std::string readLine(const std::string &prompt) {
	std::string line;
	std::cout << prompt;
	std::getline(std::cin, line);
	return line;
}

void printAvailableFlights(const std::vector<std::shared_ptr<Flight>> &flights) {
	std::cout << "Available flights:\n";
	for (std::size_t i = 0; i < flights.size(); ++i) {
		std::cout << "  " << (i + 1) << ". " << *flights[i] << "\n";
	}
}

// Not required by the assignment, but avoids undefined behavior on an out-of-range index
bool isValidFlightChoice(int choice, const std::vector<std::shared_ptr<Flight>> &flights) {
	// Use static_cast to convert flights.size() to int without compiler warnings
	return choice >= 1 && choice <= static_cast<int>(flights.size());
}

void tryBookFlight(const std::shared_ptr<Passenger> &passenger, const std::shared_ptr<Flight> &flight, int choice) {
	if (flight->addPassenger(passenger)) {
		passenger->addFlight(flight);
		std::cout << "Booked onto flight " << choice << ".\n";
	} else {
		std::cout << "Flight " << choice << " is full, could not book.\n";
	}
}

void bookPassengerOntoFlights(const std::shared_ptr<Passenger> &passenger, std::vector<std::shared_ptr<Flight>> &flights) {
	printAvailableFlights(flights);

	while (true) {
		int choice = std::stoi(readLine("Enter a flight number to book (0 to stop): "));
		if (choice == 0) { break; }

		if (isValidFlightChoice(choice, flights)) {
			tryBookFlight(passenger, flights[choice - 1], choice);
		} else {
			std::cout << "No such flight number.\n";
		}
	}
}

bool compareFlightsByAvailableSeats(const std::shared_ptr<Flight> &a, const std::shared_ptr<Flight> &b) {
	return *a < *b;
}

int main() {
	std::vector<std::shared_ptr<Flight>> flights;

	int numFlights = std::stoi(readLine("Enter number of flights: "));
	for (int i = 0; i < numFlights; ++i) {
		std::cout << "Flight " << (i + 1) << " of " << numFlights << " \n";
		std::string flightNumber = readLine("Flight number: ");
		std::string airline = readLine("Airline operator name: ");
		int maxPassengers = std::stoi(readLine("Max passengers: "));
		flights.push_back(std::make_shared<Flight>(flightNumber, airline, maxPassengers));
	}

	std::vector<std::shared_ptr<Passenger>> passengers;

	int numPassengers = std::stoi(readLine("\nEnter number of passengers: "));
	for (int i = 0; i < numPassengers; ++i) {
		std::cout << "Passenger " << (i + 1) << " of " << numPassengers << " \n";
		std::string firstName = readLine("First name: ");
		std::string lastName = readLine("Last name: ");
		int numBags = std::stoi(readLine("Number of bags: "));
		std::shared_ptr<Passenger> passenger = std::make_shared<Passenger>(firstName, lastName, numBags);

		bookPassengerOntoFlights(passenger, flights);
		passengers.push_back(passenger);
	}

	std::sort(flights.begin(), flights.end(), compareFlightsByAvailableSeats);

	std::cout << "\nFlights (sorted by available seats)\n";
	for (const std::shared_ptr<Flight> &flight : flights) {
		std::cout << *flight << "\n";
		flight->printPassengers();
		std::cout << "\n";
	}

	return 0;
}
