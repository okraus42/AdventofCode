#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <cctype>
#include <set>
#include <sstream>

void convertStringToIntegers(const std::string& str, int& a) {
	std::stringstream ss(str);
	ss >> a;
}

void	part1()
{
	int	result = 0;
	std::ifstream file("input.txt");
	// Check if the file is open
	if (!file.is_open()) {
		std::cerr << "Could not open the file!" << std::endl;
		return ;
	}

	std::string			line;
	int					a;
	int					f[1000] = {0};
	int					counts[3] = {0};
	int					three[3] = {0};

	// Read the file line by line
	while (std::getline(file, line)) {
		// std::cout << line << std::endl;  // Print each line to the console
		
		convertStringToIntegers(line, a);
		f[a] += 1;
	}
	for (int i = 0; i < 1000; i++) {
		// std::cout << i << ":" << f[i] << std::endl;
		if (f[i] > counts[0]) {
			counts[2] = counts[1];
			three[2] = three[1];
			counts[1] = counts[0];
			three[1] = three[0];
			counts[0] = f[i];
			three[0] = i;
		}
		else if (f[i] > counts[1]) {
			counts[2] = counts[1];
			three[2] = three[1];
			counts[1] = f[i];
			three[1] = i;
		}
		else if (f[i] > counts[2]) {
			counts[2] = f[i];
			three[2] = i;
		}
		// std::cout << counts[0] << ":" << counts[1] << ":" << counts[2] << ":::"
		// << three[0] << ":" << three[1] << ":" << three[2] << std::endl;
	}

	file.close();
	result = three[0] * three[1] * three[2];
	std::cout << result << std::endl;
}

void	part2()
{
	int	result = 0;
	std::ifstream file("input.txt");
	// Check if the file is open
	if (!file.is_open()) {
		std::cerr << "Could not open the file!" << std::endl;
		return ;
	}

	std::string			line;
	int					a;
	int					f[1000] = {0};
	int					counts[3] = {999, 999, 999};
	int					three[3] = {0};

	// Read the file line by line
	while (std::getline(file, line)) {
		// std::cout << line << std::endl;  // Print each line to the console
		
		convertStringToIntegers(line, a);
		f[a] += 1;
	}
	for (int i = 0; i < 1000; i++) {
		// std::cout << i << ":" << f[i] << std::endl;
		if (f[i] == 0)
			continue ;
		if (f[i] < counts[0]) {
			counts[2] = counts[1];
			three[2] = three[1];
			counts[1] = counts[0];
			three[1] = three[0];
			counts[0] = f[i];
			three[0] = i;
		}
		else if (f[i] < counts[1]) {
			counts[2] = counts[1];
			three[2] = three[1];
			counts[1] = f[i];
			three[1] = i;
		}
		else if (f[i] < counts[2]) {
			counts[2] = f[i];
			three[2] = i;
		}
		// std::cout << counts[0] << ":" << counts[1] << ":" << counts[2] << ":::"
		// << three[0] << ":" << three[1] << ":" << three[2] << std::endl;
	}

	file.close();
	result = three[0] * three[1] * three[2];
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