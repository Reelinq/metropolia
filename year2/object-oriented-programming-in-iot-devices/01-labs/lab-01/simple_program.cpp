#include <iostream>
#include <vector>
#include <iomanip>

int main() {
	int n;
	std::cout << "How many numbers do you want to enter? ";
	std::cin >> n;

	std::vector<double> numbers(n, 0.0);
	for (int i = 0; i < n; ++i) {
		std::cout << "Enter nr[" << i + 1 << "]: ";
		std::cin >> numbers[i];
	}

	double sum = 0.0;
	std::cout << std::fixed << std::setprecision(4);
	std::cout << "You entered: ";
	for (int i = 0; i < n; i++) {
		std::cout << numbers[i];
		sum += numbers[i];
		std::cout << ", ";
	}
	std::cout << "sum = " << sum << std::endl;

	return 0;
}
