#include "item.h"
#include <iomanip>

Item::Item(std::string name, int weight_grams, double price_euro, int discount_percent) {
	this->name = name;
	this->weight_grams = weight_grams;
	this->price_euro = price_euro;
	this->discount_percent = discount_percent;
}

Item::Item() : name(""), weight_grams(0), price_euro(0.0), discount_percent(0) {}

int Item::getDiscount() const { return discount_percent; }

void Item::setDiscount(int discount_percent) {
	if (discount_percent < 0) { discount_percent = 0; }
	else if (discount_percent > 100) { discount_percent = 100; }
	this->discount_percent = discount_percent;
}

double Item::getPrice() const { return price_euro * ( 1.0 - discount_percent / 100.0 ); }

void Item::setPrice(double price_euro) { this->price_euro = price_euro; }

double Item::compareHelper() const {
    double weight_kg = weight_grams / 1000.0;
    double discount_multiplier = 1.0 - discount_percent / 100.0;
    return price_euro * discount_multiplier / weight_kg;
}

std::partial_ordering Item::operator<=>(const Item& other) const {
    return compareHelper() <=> other.compareHelper();
}

bool Item::operator==(const Item& other) const {
    return compareHelper() == other.compareHelper();
}

std::ostream &operator<<(std::ostream &os, const Item &item) {
	os << "{ \"Name\": \"" << item.name
	<< "\", \"Weight\": " << item.weight_grams
	<< ", \"Price\": " << std::fixed << std::setprecision(2) << item.price_euro
	<< ", \"Discount\": " << item.discount_percent << " }";

	return os;
}

std::istream &operator>>(std::istream &is, Item &item) {
	char ch;
	std::string key, name;
	int weight_grams, discount_percent;
	double price_euro;

	if (!(is >> ch) || ch != '{') { is.setstate(std::ios::failbit); return is; }

	if (!(is >> std::quoted(key)) || key != "Name") { is.setstate(std::ios::failbit); return is; }
	if (!(is >> ch) || ch != ':') { is.setstate(std::ios::failbit); return is; }
	if (!(is >> std::quoted(name))) { is.setstate(std::ios::failbit); return is; }
	if (!(is >> ch) || ch != ',') { is.setstate(std::ios::failbit); return is; }

	if (!(is >> std::quoted(key)) || key != "Weight") { is.setstate(std::ios::failbit); return is; }
	if (!(is >> ch) || ch != ':') { is.setstate(std::ios::failbit); return is; }
	if (!(is >> weight_grams)) { is.setstate(std::ios::failbit); return is; }
	if (!(is >> ch) || ch != ',') { is.setstate(std::ios::failbit); return is; }

	if (!(is >> std::quoted(key)) || key != "Price") { is.setstate(std::ios::failbit); return is; }
	if (!(is >> ch) || ch != ':') { is.setstate(std::ios::failbit); return is; }
	if (!(is >> price_euro)) { is.setstate(std::ios::failbit); return is; }
	if (!(is >> ch) || ch != ',') { is.setstate(std::ios::failbit); return is; }

	if (!(is >> std::quoted(key)) || key != "Discount") { is.setstate(std::ios::failbit); return is; }
	if (!(is >> ch) || ch != ':') { is.setstate(std::ios::failbit); return is; }
	if (!(is >> discount_percent)) { is.setstate(std::ios::failbit); return is; }
	if (!(is >> ch) || ch != '}') { is.setstate(std::ios::failbit); return is; }

	item = Item(name, weight_grams, price_euro, discount_percent);

	return is;
}
