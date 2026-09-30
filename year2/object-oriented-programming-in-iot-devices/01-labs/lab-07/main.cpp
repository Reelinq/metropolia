#include <iostream>

using namespace std;

class Counter {
public:
	virtual void inc() = 0;
	virtual void dec() = 0;
	virtual operator int() = 0;
	virtual ~Counter() {};
};

class LimitedCounter : public Counter {
	public:
		LimitedCounter(int initial, int upper_limit) : value(initial), max(upper_limit) {}
		void inc() override {
			if (value < max) value++;
		}
		void dec() override {
			if (value != 0) value--;
		}
		operator int() override {
			return value;
		}
	private:
		int value = 0;
		int max = 0;
};

class OverflowCounter : public Counter {
	public:
		OverflowCounter(int initial, int upper_limit) : value(initial), max(upper_limit) {}
		void inc() override {
			if (value == max) value = 0;
			else value++;
		}
		void dec() override {
			if (value == 0) value = max;
			else value--;
		}
		operator int() override {
			return value;
		}
	private:
		int value = 0;
		int max = 0;
};

// you need to implement this function
void UseCounter(Counter& ctr, int num) {
	if (num > 0) {
		for (int _ = 0; _ < num; ++_) {
			ctr.inc();
		}
	} else {
		for (int _ = 0; _ < -num; ++_) {
			ctr.dec();
		}
	}
}

int main(int argc, char** argv) {
	LimitedCounter lc(0, 5);
	OverflowCounter oc(5, 9);

	cout << oc << endl;
	UseCounter(oc, 5);
	cout << oc << endl; // should display zero
	UseCounter(oc, -1);
	cout << oc << endl; // should display 9
	oc.dec();
	cout << oc << endl; // should display 8

	cout << lc << endl;
	lc.inc();
	cout << lc << endl;
	lc.dec();
	cout << lc << endl;
	for(int i = 0; i < 10; ++i) lc.inc();
	cout << lc << endl;
	UseCounter(lc, -9);
	cout << lc << endl;
	UseCounter(oc, 0);
	cout << oc << endl; // should display 8
	UseCounter(oc, 13);
	cout << oc << endl; // should display 1
	UseCounter(oc, -15);
	cout << oc << endl; // should display 6
	UseCounter(lc, 0);
	cout << lc << endl; // should display 0
	UseCounter(lc, 1000);
	cout << lc << endl; // should display 5
	UseCounter(lc, -1000);
	cout << lc << endl; // should display 0
	OverflowCounter tiny(0, 0);
	cout << tiny << endl; // should display 0
	UseCounter(tiny, 7);
	cout << tiny << endl; // should display 0

	return 0;
}
