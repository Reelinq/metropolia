#include <iostream>
#include <fstream>
#include <string>
#include <vector>

std::vector<std::string> find_all_elements(const std::string &xml, std::string tag_name);

int main() {
	std::string filename;
	std::cout << "Enter filename: ";
	std::cin >> filename;

	std::ifstream file(filename);
	std::string data, line;
	while (std::getline(file, line)) {
		data += line;
		data += "\n";
	}

	while (true) {
		std::string tag_name;
		std::cout << "Enter tag name: ";
		std::cin >> tag_name;

		if (tag_name == "stop") {
			break;
		}

		std::vector<std::string> elements = find_all_elements(data, tag_name);

		std::cout << tag_name << ": ";
		if (elements.empty()) {
			std::cout << "not found" << std::endl;
		} else {
			for (std::string element : elements) {
				std::cout << element << " ";
			}
			std::cout << std::endl;
		}
	}
}

std::vector<std::string> find_all_elements(const std::string &xml, std::string tag_name) {
	std::vector<std::string> elements;
	const std::string start_tag = "<" + tag_name + ">";
	const std::string end_tag = "</" + tag_name + ">";

	// Use size_t instead of int, because .find() returns size_t
	size_t search_pos = 0;
	size_t start_pos = xml.find(start_tag, search_pos);

	while (start_pos != std::string::npos) {
		size_t content_start = start_pos + start_tag.size();
		size_t content_end = xml.find(end_tag, content_start);

		if (content_end == std::string::npos) {
			break;
		}

		elements.push_back(xml.substr(content_start, content_end - content_start));

		search_pos = content_end + end_tag.size();
		start_pos = xml.find(start_tag, search_pos);
	}

	return elements;
}
