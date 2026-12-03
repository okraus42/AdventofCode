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

void convertStringToInteger(const std::string& str, int& a) {
	std::stringstream ss(str);
	ss >> a;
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

	std::string						line;
	std::vector<std::string>		lines;
	long long		a;

	std::vector<long long> numbers;

	// Read the file line by line
	int n = 0;
	int m = 0;
	while (std::getline(file, line)) {
		std::cout << line << std::endl;
		lines.push_back(line);
		
	}
	n = lines.size();
	m = lines[0].size();
	for (int y = 0; y < n; ++y) {
		std::cout << y << ": " << lines[y] << std::endl;
		for (int x = 0; x < m; ++x) {
			std::cout << y << ":" << x << " " << lines[y][x] << std::endl;
			if (lines[y][x] == '#') {
				for (int i = 1; i + x < m; i++) {
					if (y + i >= n)
						break ;
					if (lines[y][x + i] == '#' && lines[y + i][x] == '#' && lines[y + i][x + i] == '#')
						++result;
				}
				std::cout << y << ":" << x << " " << result << std::endl;
			}
		}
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

	std::string						line;
	std::vector<std::string>		lines;
	long long		a;

	std::vector<long long> numbers;

	// Read the file line by line
	int n = 0;
	int m = 0;
	while (std::getline(file, line)) {
		std::cout << line << std::endl;
		lines.push_back(line);
		
	}
	n = lines.size();
	m = lines[0].size();
	for (int y = 0; y < n; ++y) {
		// std::cout << y << ": " << lines[y] << std::endl;
		for (int x = 0; x < m; ++x) {
			std::cout << y << ":" << x << " " << lines[y][x] << std::endl;
			if (lines[y][x] == '#') {
				for (int i = 1; i + x < m; i++) {
					if (y + i >= n)
						break ;
					for (int j = 0; j + y < n; ++j) {
						if (y + i + j >= n)
							break ;
						if (x - j < 0)
							break;
						if (lines[y + j][x + i] == '#' && lines[y + i][x - j] == '#' && lines[y + i + j][x + i - j] == '#')
							++result;
					}
				}
				std::cout << y << ":" << x << " " << result << std::endl;
			}
		}
	}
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