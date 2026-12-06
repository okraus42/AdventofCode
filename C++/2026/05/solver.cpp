#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <vector>
#include <set>
#include <sstream>

void convertStringToIntegers(const std::string& str, long long& a, long long& b) {
	std::string cleaned = str;
	for (char& c : cleaned)
		if (!isdigit(c)) c = ' ';

	std::stringstream ss(cleaned);
	ss >> a;
	ss >> b;
}


void convertStringToInteger(const std::string& str, long long& a) {
	std::stringstream ss(str);
	ss >> a;
}


void convertIntegerToString(const long long num, std::string& str) {
	std::stringstream ss;
	ss << num;
	ss >> str;
}

void convertIntegerToOctalString(const long long num, std::string& str) {
	std::stringstream ss;
	ss << std::oct << num;
	ss >> str;
}

void press_button(std::string& input, std::string button) {
	long long n = 0;

	// std::cout << "input: " << input << " ; button: " << button << " ";

	convertStringToInteger(input, n);
	if (button[1] == '*' ){
		n *= (button[2] - '0');
		convertIntegerToString(n, input);
	}
	else if (button[1] == '/' ){
		n /= (button[2] - '0');
		convertIntegerToString(n, input);
	}
	else if (button[1] == 'o' ){
		convertIntegerToOctalString(n, input);
	}
	else if (button[1] == 'b' ){
		if (input.size() > 0)
			input.pop_back();
	}
	else if (button[2] == '-' ){
		int stop = input.size();
		for (int i = 0; i < stop; ++i) {
			if (input[i] == button[1]) {
				input[i] = button[4];
			}
		}
	}
	else {
		n = 10 * n + button[1] - '0';
		convertIntegerToString(n, input);
	}

	// std::cout << " | output: " << input << std::endl;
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




	// Read the file line by line
	std::vector<std::string> lines;
	std::string			line;
	// Read the file line by line
	while (std::getline(file, line)) {
		// std::cout << line << std::endl;  // Print each line to the console
		lines.push_back(line);
	}
	std::vector<std::string> buttons;
	std::istringstream iss(lines[0]);
	std::string button;

	while (iss >> button) {
		buttons.push_back(button);
	}
	file.close();

	std::set<std::string> outputs;
	
	int n = buttons.size();
	std::string str1;
	for (int i = 0; i < n; ++i) {
		str1 = "0";
		std::string str2;
		press_button(str1, buttons[i]);
		for (int j = 0; j < n; j++) {
			str2 = str1;
			std::string str3;
			press_button(str2, buttons[j]);
			for (int k = 0; k < n; k++) {
				str3 = str2;
				press_button(str3, buttons[k]);
				// std::cout << str3 << std::endl;
				outputs.insert(str3);
			}
		}
		
	}
	for (std::string o : outputs) {
		long long x = 0;
		// std::cout << o <<std::endl;
		convertStringToInteger(o, x);
		result += x;
	}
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




	// Read the file line by line
	std::vector<std::string> lines;
	std::string			line;
	// Read the file line by line
	while (std::getline(file, line)) {
		// std::cout << line << std::endl;  // Print each line to the console
		lines.push_back(line);
	}
	std::vector<std::string> buttons;
	std::istringstream iss(lines[0]);
	std::string button;

	while (iss >> button) {
		buttons.push_back(button);
	}
	file.close();

	std::set<std::string> outputs;
	
	int n = buttons.size();
	std::string start = "0";
	outputs.insert(start);
	int cycles = 999;
	bool found_new = true;
	std::set<std::string> new_outputs;
	new_outputs.insert(start);
	while (found_new) {
		found_new = false;
		std::string str1;
		std::set<std::string> temp_outputs;
		for (std::string str : new_outputs) {
			for (int i = 0; i < n; i++) {
				str1 = str;
				press_button(str1, buttons[i]);
				if (str1.size() < 5 && outputs.find(str1) == outputs.end()) {
					// std::cout << str1 << std::endl;;
					temp_outputs.insert(str1);
					found_new = true;
				}
			}
		}
		outputs.insert(new_outputs.begin(), new_outputs.end());
		new_outputs = temp_outputs;
	}
	
	for (std::string o : outputs) {
		long long x = 0;
		// std::cout << o <<std::endl;
		convertStringToInteger(o, x);
		result += x;
	}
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