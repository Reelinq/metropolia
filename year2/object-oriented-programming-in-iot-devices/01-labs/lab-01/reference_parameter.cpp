#include <iostream>
#include <string>

bool findAndReplace(std::string &str, char findChar, char replaceChar);

int main() {
	std::string input;
	char findChar;
	char replaceChar;

	while (true) {
		std::cout << "Enter a string or \"stop\": ";

		// Use getline, so program can work with whitespaces.
		std::getline(std::cin, input);

		if (input == "stop") {
			break;
		}

		std::cout << "Enter character to find: ";
		std::cin >> findChar;

		std::cout << "Enter replacement character: ";
		std::cin >> replaceChar;

		// Discard leftover newline before the next getline()
		std::cin.ignore();

		if (findAndReplace(input, findChar, replaceChar)) {
			std::cout << "Result: " << input << std::endl;
		}
	}
}

bool findAndReplace(std::string &str, char findChar, char replaceChar) {
	bool changed = false;

	// Use size_t instead of int to avoid compiler warnings
	for (size_t i = 0; i < str.length(); i++) {
		if (str[i] == findChar) {
			str[i] = replaceChar;
			changed = true;
		}
	}

	return changed;
}
