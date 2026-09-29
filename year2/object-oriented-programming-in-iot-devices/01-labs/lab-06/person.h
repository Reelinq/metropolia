#pragma once

#include <string>

class Person {
public:
	Person(const char *name = "nobody");
	virtual ~Person() = default;
	virtual void identity() const;
	virtual void interrogate();
private:
	std::string name;
};
