#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <vector>
#include <sstream>
#include <cmath>
#include <algorithm>

void convertStringToIntegers(const std::string& str, std::vector<long long>& nums) {
	std::string cleaned = str;
	for (char& c : cleaned)
		if (!isdigit(c)) c = ' ';

	std::stringstream ss(cleaned);
	long long num;
	while (ss >> num) {
		nums.push_back(num);
	}
}

void convertIntegerToString(const long long num, std::string& str) {
	std::stringstream ss;
	ss << num;
	ss >> str;
}

std::vector<std::string> convertStringtoWords(std::string& str) {
	int n = str.size();
	for (int i = 0; i < n; ++i) {
		if (str[i] == ',') {
			str[i] = ' ';
		}
	}

	std::stringstream ss;
	ss << str;
	std::vector<std::string> v;
	std::string word;
	while (ss >> word) {
		v.push_back(word);
		word = "";
	}
	return v;
}

char findChar(const std::string& seed, long long n)
{
	long long stop = seed.size();

	while (n > stop)
	{
		long long lo = 1, hi = 10000000000L;

		while (lo < hi)
		{
			long long mid = lo + (hi - lo) / 2;

			if (stop + mid * (mid + 1) / 2 >= n)
				hi = mid;
			else
				lo = mid + 1;
		}

		long long i = lo;
		long long previousLength = stop + i * (i - 1) / 2;

		n = 2 * i + previousLength - n;
	}

	return seed[n - 1];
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


	
	std::vector<long long>	nums;
	std::vector<std::vector<long long>>	numbers;

	// Read the file line by line
	std::vector<std::string> lines;
	std::string			line;
	// Read the file line by line
	while (std::getline(file, line)) {
		// std::cout << line << std::endl;  // Print each line to the console
		
		lines.push_back(line);
	}
	int n = lines.size();
	
	
	std::vector<std::string> words;

	words = convertStringtoWords(lines[0]);
	std::string seed = words[1];
	words = convertStringtoWords(lines[1]);
	long passstart = std::stoll(words[2]) - 1;
	words = convertStringtoWords(lines[2]);
	long passlen = std::stoll(words[2]);
	std::cout << seed << ":" << passstart << "|" << passlen <<std::endl;

	std::string haystack = seed;
	int i = 1;
	while (haystack.size() < passstart + passlen) {
		std::string add = haystack.substr(i - 1, i);
		std::reverse(add.begin(), add.end());
		haystack += add;
		// std::cout << haystack << std::endl;
		i++;
	}
	std::string password = haystack.substr(passstart, passlen);
	
	file.close();
	std::cout << password << std::endl;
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


	
	std::vector<long long>	nums;
	std::vector<std::vector<long long>>	numbers;

	// Read the file line by line
	std::vector<std::string> lines;
	std::string			line;
	// Read the file line by line
	while (std::getline(file, line)) {
		// std::cout << line << std::endl;  // Print each line to the console
		
		lines.push_back(line);
	}
	int n = lines.size();
	
	
	std::vector<std::string> words;

	words = convertStringtoWords(lines[0]);
	std::string seed = words[1];
	words = convertStringtoWords(lines[1]);
	long long passstart = std::stoll(words[2]) + 100000000000000;
	words = convertStringtoWords(lines[2]);
	long long passlen = std::stoll(words[2]);
	std::cout << seed << ":" << passstart << "|" << passlen << std::endl;

	std::string password;
	for (long long start = passstart; start < passstart + passlen; ++start) {
		password += findChar(seed, start);
	}
	
	file.close();
	
	std::cout << password << std::endl;
}

int	main(void)
{
	//part1
	part1();
	//part2
	part2();
	return (0);
}