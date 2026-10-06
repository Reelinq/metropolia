#include <iostream>
#include <string>

#include "CourseManager.h"

using namespace std;

int main() {
	CourseManager manager;

	string input;
	bool running = true;

	while (running) {
		cout << "Enter name or \"stop\" or \"print\": ";
		getline(cin, input);

		running = manager.handleInput(input);
	}

	return 0;
}
