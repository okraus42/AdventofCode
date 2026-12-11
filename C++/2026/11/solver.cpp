#include <iostream>
#include <fstream>
#include <string>
#include <unordered_set>
#include <vector>
#include <sstream>
#include <map>

std::vector<std::string> convertStringtoWords(std::string& str) {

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

void	normalise(std::vector<std::pair<long long, long long>>& accs) {
	std::vector<std::pair<long long, long long>> normalised;
	int n = accs.size();
	std::sort(accs.begin(), accs.end());

	normalised.push_back(accs[0]);
	for (int i = 1; i < n; ++i) {
		std::pair<long long, long long>& last = normalised.back();
		std::pair<long long, long long> current = accs[i];

		// Overlapping or adjacent intervals
		if (current.first <= last.second || current.first == last.second + 1) {
			last.second = std::max(last.second, current.second);
		}
		else {
			normalised.push_back(current);
		}
	}
	accs = normalised;
}

long long	get_size(std::vector<std::pair<long long, long long>>& accs) {
	long long size = 0;
	for (std::pair<long long, long long> p : accs) {
		// std::cout << p.first << ":" << p.second << std::endl;
		size += p.second - p.first + 1;
	}
	return size;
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

	long long acc = 2026;

	// Read the file line by line
	std::vector<std::string> lines;
	std::string			line;
	// Read the file line by line
	while (std::getline(file, line)) {
		// std::cout << line << std::endl;  // Print each line to the console
		lines.push_back(line);
	}
	for (auto line : lines)
	{
		// std::cout << line << std::endl;
		
		std::vector<std::string> instructions = convertStringtoWords(line);

		if ((instructions.size() < 9) || (instructions[7] == ">" && acc > std::stoll(instructions[8])) || (instructions[7] == "<" && acc < std::stoll(instructions[8]))) {
			if (instructions[3] == "+" ) {
				acc = acc + std::stoll(instructions[4]); 
			}
			else {
				acc = std::stoll(instructions[2]) - acc; 
			}
		}
		// std::cout << acc << std::endl;
	}
	
	file.close();
	result = acc;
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

	std::vector<std::pair<long long, long long>> accs = {{2026, 2026}};

	// Read the file line by line
	std::vector<std::string> lines;
	std::string			line;
	// Read the file line by line
	while (std::getline(file, line)) {
		// std::cout << line << std::endl;  // Print each line to the console
		lines.push_back(line);
	}
	for (int i = lines.size() - 1; i >= 0; --i)
	{
		std::string line = lines[i];
		// std::cout << line << std::endl;
		
		std::vector<std::pair<long long, long long>>olds = accs;
		accs.clear();
		std::vector<std::string> instructions = convertStringtoWords(line);
		for (std::pair<long long, long long> acc_pair : olds)
			if ((instructions.size() < 9)) {
				if (instructions[3] == "+" ) {
					acc_pair.first -= std::stoll(instructions[4]);
					acc_pair.second -= std::stoll(instructions[4]); 
				}
				else {
					acc_pair.first = std::stoll(instructions[2]) - acc_pair.first;
					acc_pair.second = std::stoll(instructions[2]) - acc_pair.second;
				}
				if (acc_pair.first > acc_pair.second)
					std::swap(acc_pair.first, acc_pair.second);
				accs.push_back(acc_pair);
			}
			else {
				long long threshold = std::stoll(instructions[8]);
				std::pair<long long, long long> acc1 = acc_pair;
				std::pair<long long, long long> acc2 = acc_pair;
				if (instructions[3] == "+") {
					acc2.first -= std::stoll(instructions[4]);
					acc2.second -= std::stoll(instructions[4]);
				}
				else {
					acc2.first = std::stoll(instructions[2]) - acc_pair.first;
					acc2.second = std::stoll(instructions[2]) - acc_pair.second;
				}
				if (acc2.first > acc2.second)
					std::swap(acc2.first, acc2.second);

				if (instructions[7] == ">"){
					acc1.second = std::min(acc1.second, threshold);
				}
				else {
					acc1.first = std::max(acc1.first, threshold);
				} 
				if (acc1.first <= acc1.second)
					accs.push_back(acc1);

				if (instructions[7] == ">") {
					acc2.first = std::max(acc2.first, threshold + 1);
				}
				else {
					acc2.second = std::min(acc2.second, threshold - 1);
				}
				if (acc2.first <= acc2.second)
					accs.push_back(acc2);
			}
			normalise(accs);
	}
	// for (long long acc : accs) {
	// 	std::cout << acc << ", ";
	// }
	// std::cout << std::endl;
	file.close();
	result = get_size(accs);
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