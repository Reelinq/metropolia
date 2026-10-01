#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Observer {
	public:
		virtual void Update() = 0;
};

class Subject {
	public:
		virtual void Attach(Observer *o) = 0;
		virtual void Notify() = 0;
};

class NamedObserver : public Observer {
	public:
		NamedObserver(const string &name) : name(name) {}
		void Update() override {
			cout << name << " got update" << endl;
		}
	private:
		string name;
};

class Counter {
public:
	virtual void inc() = 0;
	virtual void dec() = 0;
	virtual operator int() = 0;
	virtual ~Counter() {};
};

class LimitedCounter : public Counter, public Subject {
	public:
		LimitedCounter(int initial, int upper_limit) : value(initial), max(upper_limit) {}
		void inc() override {
			if (value < max) value++;
			else Notify();
		}
		void dec() override {
			if (value != 0) value--;
			else Notify();
		}
		operator int() override {
			return value;
		}
		void Attach(Observer *o) override {
			observers.push_back(o);
		}
		void Notify() override {
			for (Observer *o : observers) o->Update();
		}
	private:
		int value = 0;
		int max = 0;
		vector<Observer*> observers;
};

class OverflowCounter : public Counter, public Subject {
	public:
		OverflowCounter(int initial, int upper_limit) : value(initial), max(upper_limit) {}
		void inc() override {
			if (value == max) { value = 0; Notify(); }
			else value++;
		}
		void dec() override {
			if (value == 0) { value = max; Notify(); }
			else value--;
		}
		operator int() override {
			return value;
		}
		void Attach(Observer *o) override {
			observers.push_back(o);
		}
		void Notify() override {
			for (Observer *o : observers) o->Update();
		}
	private:
		int value = 0;
		int max = 0;
		vector<Observer*> observers;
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

	NamedObserver red("red");
	NamedObserver green("green");
	NamedObserver blue("blue");

	lc.Attach(&red);
	lc.Attach(&blue);
	oc.Attach(&green);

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
