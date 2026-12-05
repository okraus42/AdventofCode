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
	std::string path = "roygbv";
	char next[128] = {};
	next['r'] = 'o';
	next['o'] = 'y';
	next['y'] = 'g';
	next['g'] = 'b';
	next['b'] = 'v';

	// Read the file line by line
	std::vector<std::string> lines;
	std::string			line;
	// Read the file line by line
	while (std::getline(file, line)) {
		// std::cout << line << std::endl;  // Print each line to the console
		lines.push_back(line);
	}
	int xyz = 0;
	for (std::string line : lines) {
		++xyz;
		// std::cout << xyz << ": " << line << std::endl;
		int n = line.size();
		int match = 0;
		std::string test = "r";
		while (!match) {
			
			
			// std::cout << "t: " << test << std::endl;
			int l = test.size();
			match = 1;
			for (int i = 0; i < n; i++) {
				if (line[i] != '?' && test[i % l] != line[i]) {
					match = 0;
					break ;
				}
			}
			if (!match) {
				if (test[l - 1] == 'v') {
					for (int j = 1; l - j >= 0; j++) {
						// std::cout << l - j << " " << test << std::endl;
						if (test[l - j] == 'v') {
							test[l - j] = 'r';
							// std::cout << "a: " << test << std::endl;
						}
						else {
							test[l - j] = next[test[l - j]];
							// std::cout << "b" << std::endl;
							break ;
						}
						// std::cout << (l - j == 0) << " " << test << std::endl;
						if (l - j == 0 && test[0] == 'r') {
							test.push_back('r');
							// std::cout << "c: " << test << std::endl;
							break ;
						}
					}
				}
				else
					test[l - 1] = next[test[l - 1]];
			}
		}
		// std::cout << test.size() << ": " << test << std::endl;
		result += test.size();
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
	std::string path = "roygbv";
	char next[128] = {};
	next['r'] = 'o';
	next['o'] = 'y';
	next['y'] = 'g';
	next['g'] = 'b';
	next['b'] = 'v';

	// Read the file line by line
	std::vector<std::string> lines;
	std::string			line;
	// Read the file line by line
	while (std::getline(file, line)) {
		// std::cout << line << std::endl;  // Print each line to the console
		lines.push_back(line);
	}
	int xyz = 0;
	std::string barcode;
	for (std::string line : lines) {
		barcode += line;
	}
	int n = barcode.size();
	while (++result) {
		std::string test(result, '?');
		int l = test.size();
		int i = 0;
		for (; i < n; i++) {
			if (barcode[i] != '?') {
				if (test[i % l] == '?')
					test[i % l] = barcode[i];
				else if (test[i % l] != barcode[i])
					break ;
			}
			// std::cout << i << ":" << i % l << ": " << test << std::endl;
		}
		// std::cout << test << std::endl;
		if (i == n) {
			break ;
		}
	}
	// std::cout << barcode << std::endl;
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