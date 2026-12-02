#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <vector>
#include <sstream>

void convertStringToIntegers(const std::string& str, std::vector<long long>& numbers) {
	std::string cleaned = str;
	for (char& c : cleaned)
		if (!isdigit(c)) c = ' ';

	std::stringstream ss(cleaned);
	long long num;
	while (ss >> num) {
		numbers.push_back(num);
	}
}

void convertIntegerToString(const long long num, std::string& str) {
	std::stringstream ss;
	ss << num;
	ss >> str;
}


void	part1()
{
	long long	result = 0;
	std::ifstream file("input.txt");
	// Check if the file is open
	if (!file.is_open()) {
		std::cerr << "Could not open the file!" << std::endl;
		return ;
	}

	std::string		line;

	std::string path = "roygbv";
	int len = 6;
	// int pos = 0;

	// Read the file line by line
	while (std::getline(file, line)) {
		std::cout << line << std::endl;  // Print each line to the console
		for (char c : line) {
			while (c != path[result % 6]) {
				result++;
			}
			result++;
		}
		result--;
	}
	
	file.close();
	std::cout << result << std::endl;
}

void	part2()
{
	long long	result = 0;
	std::ifstream file("input.txt");
	// Check if the file is open
	if (!file.is_open()) {
		std::cerr << "Could not open the file!" << std::endl;
		return ;
	}

	std::string		line;

	std::string path = "roygbv";
	int r = 0;
	int v = 0;
	int b = 0;
	int g = 0;
	int y = 0;
	int o = 0;
	int len = 6;
	// int pos = 0;

	// Read the file line by line
	while (std::getline(file, line)) {
		std::cout << line << std::endl;  // Print each line to the console
		for (char c : line) {
			if (c == 'r')
				++r;
			else if (c == 'v')
				++v;
			else if (c == 'b')
				++b;
			else if (c == 'g')
				++g;
			else if (c == 'y')
				++y;
			else if (c == 'o')
				++o;
		}
	}
	result = 6 * r + 6 * v - 1 + 6 * b - 1 + 6 * g - 1 + 6 * y - 1 + 6 * o - 1; 
	file.close();
	std::cout << result << std::endl;
}

int	main(void)
{
	//part1
	part1();
	//part2
	part2();
	return (0);
}