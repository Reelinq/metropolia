#include "CourseManager.h"

#include <iostream>
#include <iomanip>

using namespace std;

void CourseManager::addCourse(const string& name) {
	int credits;
	int grade;

	cout << "Enter Credits: ";
	cin >> credits;

	cout << "Enter Grade: ";
	cin >> grade;

	cin.ignore();

	courses[name] = make_pair(credits, grade);
}

void CourseManager::printCourses() const {
	double totalPoints = 0;
	int totalCredits = 0;

	for (const auto& [name, values] : courses) {
		// string name = course.first;
		int credits = values.first;
		int grade = values.second;

		cout << name << " (" << credits << " cr): " << grade << endl;

		totalPoints += credits * grade;
		totalCredits += credits	;
	}

	double gpa = 0;

	if (totalCredits != 0) {
		gpa = totalPoints / totalCredits;
	}

	cout << fixed << setprecision(2);
	cout << "GPA: " << gpa << endl;
}

bool CourseManager::handleInput(const string& input) {
	if (input == "stop") { return false; }

	if (input == "print") {
		printCourses();
		return true;
	}

	addCourse(input);
	return true;
}
