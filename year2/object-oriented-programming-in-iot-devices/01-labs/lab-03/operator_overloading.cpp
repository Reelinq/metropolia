#include "item.h"
#include <algorithm>
#include <limits>
#include <vector>

std::vector<Item> readItems();
Item readItemFields(const std::string &name);
void sortAndPrint(std::vector<Item> &items);
void discountItems(std::vector<Item> &items);

int main() {
	std::vector<Item> items = readItems();

	discountItems(items);
}

std::vector<Item> readItems() {
	std::vector<Item> items;

	while (true) {
		std::string name;
		std::cout << "Enter item name (\"stop\" to finish, \"json\" for JSON input): ";
		std::getline(std::cin, name);

		if (name == "stop") { break; }

		else if (name == "json") {
			Item item; // Default values, will be overwritten by readItemFields()
			std::cout << "Enter item as JSON\n";
			std::cin >> item;
			items.push_back(item);
		} else { items.push_back(readItemFields(name)); }

		// Remove the leftover newline so the next getline() waits for user input
		std::cin.ignore();
	}

	sortAndPrint(items);
	return items;
}

Item readItemFields(const std::string &name) {
	int weight_grams = 0, discount_percent = 0;
	double price_euro = 0.0;

	std::cout << "Enter weight in grams: ";
	std::cin >> weight_grams;

	std::cout << "Enter price in euros: ";
	std::cin >> price_euro;

	std::cout << "Enter discount percent: ";
	std::cin >> discount_percent;

	return Item(name, weight_grams, price_euro, discount_percent);
}

void sortAndPrint(std::vector<Item> &items) {
	std::sort(items.begin(), items.end());

	double net_worth = 0.0;
	for (std::size_t i = 0; i < items.size(); ++i) {
		std::cout << i+1 << ": " << items[i] << "\n";
		net_worth += items[i].getPrice();
	}
	std::cout << "Net worth: " << net_worth << " euros\n\n";
}

void discountItems(std::vector<Item> &items) {
	while (true) {
		std::string input;
		std::cout << "Enter index of item to discount (\"stop\" to quit): ";
		std::getline(std::cin, input);

		if (input == "stop") { break; }

		int index = std::stoi(input);

		int discount = 0;
		std::cout << "Enter discount percentage for item \"" << index << "\": ";
		std::cin >> discount;

		// Remove the leftover newline so the next getline() waits for user input
		std::cin.ignore();

		items[index].setDiscount(discount);

		sortAndPrint(items);
	}
}
