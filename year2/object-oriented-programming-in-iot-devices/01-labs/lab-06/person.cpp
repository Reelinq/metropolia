#include "person.h"
#include <iostream>

Person::Person(const char *name) : name(name) {}

void Person::identity() const {
	std::cout << "My name is: " << name << std::endl;
}

void Person::interrogate() {}
