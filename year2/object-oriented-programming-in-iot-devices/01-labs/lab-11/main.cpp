#include <iostream>
#include <iomanip>
#include <type_traits>

using namespace std;

template<class T>
void printHex(T value) {
	if constexpr (is_integral_v<T>) {
		cout << hex << setw(sizeof(T) * 2)
			<< setfill('0') << +value << dec;
	} else {
		cout << "[noint]";
	}
}

int main() {
	char n = 'k';
	short a = 15;
	int b = 255;
	long long c = 123456789;
	double d = 3.14;
	float e = 2.5f;

	printHex(n); cout << '\n';
	printHex(a); cout << '\n';
	printHex(b); cout << '\n';
	printHex(c); cout << '\n';
	printHex(d); cout << '\n';
	printHex(e); cout << '\n';
}
