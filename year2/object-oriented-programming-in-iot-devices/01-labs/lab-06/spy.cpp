#include "spy.h"
#include <iostream>

Spy::Spy(const char *name, const char *alias, int resistance)
	: Person(name), alias(alias), resistance(resistance) {}

void Spy::set_identity(const char *alias) {
	this->alias = alias;
}

void Spy::identity() const {
	if (resistance > 0) {
		std::cout << "My name is: " << alias << std::endl;
	} else {
		Person::identity();
		std::cout << "My alias is: " << alias << std::endl;
	}
}

void Spy::interrogate() {
	--resistance;
}
