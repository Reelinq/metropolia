#include <deque>
#include <iostream>

class RunningAverage {
	public:
		RunningAverage(int n) {
			size = n;
		}

		void add_value(int value) {
			if (values.size() == size) {
				values.pop_front();
			}
			values.push_back(value);
		}

		double get_average() {
			double sum = 0.0;
			for (int value : values) {
				sum += value;
			}
			return sum / values.size();
		}

	private:
		int size;
		std::deque<int> values;
};

int main() {
	RunningAverage avg(5);

	while (true) {
		int number;
		std::cout << "Enter a number: ";
		std::cin >> number;

		if (number == 0) {
			std::cout << "Average: " << avg.get_average() << std::endl;
			break;
		}

		avg.add_value(number);
		std::cout << "Average: " << avg.get_average() << std::endl;
	}
}
