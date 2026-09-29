#pragma once

#include "person.h"
#include <string>

class Spy : public Person {
public:
	Spy(const char *name, const char *alias, int resistance);
	~Spy() = default;
	void set_identity(const char *alias);
	void identity() const override;
	void interrogate() override;
private:
	std::string alias;
	int resistance;
};
