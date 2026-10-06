#pragma once

#include <map>
#include <string>
#include <utility>

class CourseManager {
	public:
		void addCourse(const std::string& name);
		void printCourses() const;
		bool handleInput(const std::string& input);

	private:
		std::map<std::string, std::pair<int, int>> courses;
};
