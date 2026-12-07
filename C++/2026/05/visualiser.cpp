#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <vector>
#include <set>
#include <map>
#include <sstream>
#include <thread>
#include <chrono>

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

void press_button(int &input, std::string button) {
	long long n = input;

	// std::cout << "input: " << input << " ; button: " << button << " ";

	
	if (button[1] == '*' ){
		n *= (button[2] - '0');
		
	}
	else if (button[1] == '/' ){
		n /= (button[2] - '0');
		
	}
	else if (button[1] == 'o' ){
		std::string str;
		convertIntegerToOctalString(n, str);
		convertStringToInteger(str, n);
	}
	else if (button[1] == 'b' ){
		n /= 10;
	}
	else if (button[2] == '-' ){
		std::string str;
		convertIntegerToString(n, str);
		int stop = str.size();
		for (int i = 0; i < stop; ++i) {
			if (str[i] == button[1]) {
				str[i] = button[4];
			}
		}
		convertStringToInteger(str, n);
	}
	else {
		n = 10 * n + button[1] - '0';
		
	}
	input = n;
	// std::cout << " | output: " << input << std::endl;
}

void	display(std::set<int> next) {
	static int	i = 1;
	static int	m[10000];
	static std::vector<std::string> colours = {
	"",
    "\033[48;2;255;0;0m",       //  0 - Red
    "\033[48;2;255;96;0m",      //  1 - Orange-red
    "\033[48;2;255;192;0m",     //  2 - Orange
    "\033[48;2;192;255;0m",     //  3 - Yellow-lime
    "\033[48;2;96;255;0m",      //  4 - Lime
    "\033[48;2;0;255;0m",       //  5 - Green
    "\033[48;2;0;255;128m",     //  6 - Mint
    "\033[48;2;0;255;255m",     //  7 - Cyan
    "\033[48;2;0;128;255m",     //  8 - Sky blue
    "\033[48;2;0;0;255m",        //  9 - Blue
    "\033[48;2;96;0;255m",       // 10 - Indigo
    "\033[48;2;192;0;255m",      // 11 - Violet
    "\033[48;2;255;0;255m",      // 12 - Magenta
    "\033[48;2;255;0;192m",      // 13 - Pink
    "\033[48;2;255;0;128m",      // 14 - Rose
    "\033[48;2;255;0;64m"        // 15 - Crimson
};

	for (int a : next) {
		// std::cout << a << std::endl;
		if (!m[a])
			m[a] = i;
	}
	i++;
	std::cout << "\033[H";
	for (int j = 0; j < 10000; j++) {
		if (j % 200 == 0)
			std::cout << "\n";
		if (m[j]) {
			std::cout << colours[m[j]]
			<< " "
			<< "\033[0m";
		}
		else {
			std::cout << " ";
		}
	}
	std::cout << "\n\n\n" << std::endl;
	std::this_thread::sleep_for(std::chrono::milliseconds(500));
}

void	magic()
{
	std::cout << "\033[2J\033[H" << std::endl;
	std::this_thread::sleep_for(std::chrono::milliseconds(5000));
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

	std::set<int> outputs;
	
	int n = buttons.size();
	int start = 0;
	outputs.insert(start);
	bool found_new = true;
	std::set<int> new_outputs;
	new_outputs.insert(start);
	display(new_outputs);
	while (found_new) {
		
		found_new = false;
		int yyy;
		std::set<int> temp_outputs;
		for (int xxx : new_outputs) {
			for (int i = 0; i < n; i++) {
				yyy = xxx;
				press_button(yyy, buttons[i]);
				if (yyy < 10000 && outputs.find(yyy) == outputs.end()) {
					// std::cout << str1 << std::endl;;
					temp_outputs.insert(yyy);
					found_new = true;
				}
			}
		}
		outputs.insert(new_outputs.begin(), new_outputs.end());
		new_outputs = temp_outputs;
		display(new_outputs);
	}
	
	for (int o : outputs) {
		result += o;
	}
	// std::cout << result << std::endl;
}

int	main(void)
{
	magic();
	return (0);
}