#pragma once

#include <iostream>
#include <string>
#include <compare>

class Item {
	public:
		Item(std::string name, int weight_grams, double price_euro, int discount_percent);
		Item();
		int getDiscount() const;
		void setDiscount(int discount_percent);
		double getPrice() const;
		void setPrice(double price_euro);
		double compareHelper() const;
		std::partial_ordering operator<=>(const Item &other) const;
		bool operator==(const Item &other) const;

		friend std::ostream& operator<<(std::ostream &os, const Item &item);
		friend std::istream& operator>>(std::istream &is, Item &item);

	private:
		std::string name;
		int weight_grams;
		double price_euro;
		int discount_percent;
};
