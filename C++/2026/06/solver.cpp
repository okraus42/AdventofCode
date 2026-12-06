#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <vector>
#include <map>
#include <set>
#include <sstream>
#include <iomanip>

void update_grid(int (*grid)[100], int (*grid2)[100]) {
	for (int y = 0; y < 42; ++y) {
		for (int x = 0; x < 42; ++x) {
			grid2[y][x] = grid[y][x];
		}
	}
}

void rotate_grid(int (*grid)[100], int n) {
	for (int i = 0; i < n; i++) {
		for (int j = i + 1; j < n; j++) {
			std::swap(grid[i][j], grid[j][i]);
		}
}

	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n / 2; j++) {
			std::swap(grid[i][j], grid[i][n - 1 - j]);
		}
	}
}

void flip_grid_horizontally(int (*grid)[100], int n) {
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n / 2; j++) {
			std::swap(grid[i][j], grid[i][n - 1 - j]);
		}
}
}

void flip_grid_vertically(int (*grid)[100], int n) {
	for (int i = 0; i < n / 2; i++) {
		for (int j = 0; j < n; j++) {
			std::swap(grid[i][j], grid[n - 1 - i][j]);
		}
}
}

void find_number(int (*grid)[100], int n, int& x, int &y) {
	for (y = 0; y < 100; ++y) {
		for (x = 0; x < 100; ++x) {
			if (n == grid[y][x]) {
				return ;
			}
		}
	}
}

void check_alignment(int (*grid)[100], int& x_2026, int &y_2026) {
	// The light with ID 1 goes at coordinates 47,30.
	// The light with ID 2 goes at coordinates 29,59.
	// The light with ID 3 goes at coordinates 56,35.
	int x1;
	int y1;
	int x2;
	int y2;
	int x3;
	int y3;
	find_number(grid, 1, x1, y1);
	find_number(grid, 2, x2, y2);
	find_number(grid, 3, x3, y3);
	int offset_x = 47 - x1;
	int offset_y = 30 - y1;

	if (offset_x == 29 - x2 && offset_y == 59 - y2 && offset_x == 56 - x3 && offset_y == 35 - y3) {
		int xx;
		int yy;
		find_number(grid, 2026, xx, yy);
		x_2026 = xx + offset_x;
		y_2026 = yy + offset_y;
	}
}

std::vector<int> convertStringToIntegers(const std::string& str) {
	std::string cleaned = str;
	for (char& c : cleaned)
		if (!isdigit(c)) c = ' ';

	int n;
	std::vector<int> v;
	std::stringstream ss(cleaned);
	while (ss >> n)
		v.push_back(n);
	return v;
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


void	part1()
{
	long long	result = 0;
	std::ifstream file("input.txt");
	// Check if the file is open
	if (!file.is_open()) {
		std::cerr << "Could not open the file!" << std::endl;
		return ;
	}

	int grid[100][100];
	std::map<int,std::vector<int>> connections;
	// Read the file line by line
	std::vector<std::string> lines;
	std::string			line;
	
	// Read the file line by line
	while (std::getline(file, line)) {
		// std::cout << line << std::endl;  // Print each line to the console
		lines.push_back(line);
	}
	for (std::string str : lines) {
		int key = 0;
		std::vector<int> values;
		std::vector<int> nums = convertStringToIntegers(str);
		// std::cout << nums[0] << "-";
		for (int i = 1; i < nums.size(); ++i) {
			// std::cout << nums[i] << ",";
		}
		// std::cout << std::endl;

		if (connections.find(nums[0]) == connections.end()) {
			std::vector<int> v;
			for (int i = 1; i < nums.size(); ++i) {
				v.push_back(nums[i]);
			}
			connections[nums[0]] = v;
		}
		else {
			for (int i = 1; i < nums.size(); ++i) {
				connections[nums[0]].push_back(nums[i]);
			}
		}
		for (int i = 1; i < nums.size(); ++i) {
			if (connections.find(nums[i]) == connections.end()) {
				std::vector<int> v;
				v.push_back(nums[0]);
				connections[nums[i]] = v;
			}
			else {
				connections[nums[i]].push_back(nums[0]);
			}
		}
	}

	//find corner
	int corner;
	for (auto it = connections.begin(); it != connections.end(); ++it) {
		if (it->second.size() == 2) {
			corner = it->first;
			break ;
		}
	}

	//build grid
	int x = 0;
	int y = 0;
	bool is_final = false;
	int d = 0;

	std::set<int> placed;

	grid[0][0] = corner;
	placed.insert(corner);
	while (!is_final) {
		d++;
		y = 0;
		x = d;
		// std::cout << "s: y=" << y << ", x=" << x << std::endl;
		for (int n : connections[grid[y][x - 1]]) {
			// std::cout << grid[y][x - 1] << ":" << n << std::endl;
			if (placed.find(n) == placed.end()) {
				if (connections[n].size() == 2) {
					is_final = true;
				}
				if (connections[n].size() < 4) {
					placed.insert(n);
					// std::cout << n << std::endl;
					grid[y][x] = n;
					break ;
				}
			}
		}
		y++;
		x--;
		while (x > 0) {
			// std::cout << "m1: y=" << y << ", x=" << x << std::endl;
			int fill = 0;
			for (int n : connections[grid[y][x - 1]]) {
				for (int m : connections[grid[y - 1][x]]) {
					if (placed.find(n) == placed.end() && m == n) {
						fill = m;
					}
				}
			}
			// std::cout << fill << std::endl;
			placed.insert(fill);
			grid[y][x] = fill;
			y++;
			x--;
			// std::cout << "m2: y=" << y << ", x=" << x << std::endl;
		}
		// std::cout << "e: y=" << y << ", x=" << x << std::endl;
		for (int n : connections[grid[y - 1][x]]) {
			if (placed.find(n) == placed.end()) {
				if (connections[n].size() == 2) {
					if (is_final != true) {
						std::cerr << "WTF!!!" << std::endl;
					}
					is_final = true;
				}
				if (connections[n].size() < 4) {
					placed.insert(n);
					// std::cout << n << std::endl;
					grid[y][x] = n;
					break ;
				}
			}
		}
	}
	int n = d;
	while (d > 0) {
		d--;
		y = n - d;
		x = n;
		// std::cout << "s2: y=" << y << ", x=" << x << std::endl;
		for (int n : connections[grid[y][x - 1]]) {
			if (placed.find(n) == placed.end()) {
				if (connections[n].size() == 2) {
					is_final = true;
				}
				if (connections[n].size() < 4) {
					placed.insert(n);
					// std::cout << n << std::endl;
					grid[y][x] = n;
					break ;
				}
			}
		}
		y++;
		x--;
		while (x > 0) {
			// std::cout << "m3: y=" << y << ", x=" << x << std::endl;
			int fill = 0;
			for (int n : connections[grid[y][x - 1]]) {
				for (int m : connections[grid[y - 1][x]]) {
					if (placed.find(n) == placed.end() && m == n) {
						fill = m;
					}
				}
			}
			// std::cout << fill << std::endl;
			placed.insert(fill);
			grid[y][x] = fill;
			y++;
			x--;
			// std::cout << "m4: y=" << y << ", x=" << x << std::endl;
		}
		// std::cout << "e2: y=" << y << ", x=" << x << std::endl;
		for (int n : connections[grid[y - 1][x]]) {
			if (placed.find(n) == placed.end()) {
				if (connections[n].size() == 2) {
					if (is_final != true) {
						std::cerr << "WTF!!!" << std::endl;
					}
					is_final = true;
				}
				if (connections[n].size() < 4) {
					placed.insert(n);
					// std::cout << n << std::endl;
					grid[y][x] = n;
					break ;
				}
			}
		}
	}
	result = grid[n / 2][n / 2];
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

	int grid[100][100];
	std::map<int,std::vector<int>> connections;
	// Read the file line by line
	std::vector<std::string> lines;
	std::string			line;
	
	// Read the file line by line
	while (std::getline(file, line)) {
		// std::cout << line << std::endl;  // Print each line to the console
		lines.push_back(line);
	}
	for (std::string str : lines) {
		int key = 0;
		std::vector<int> values;
		std::vector<int> nums = convertStringToIntegers(str);
		// std::cout << nums[0] << "-";
		for (int i = 1; i < nums.size(); ++i) {
			// std::cout << nums[i] << ",";
		}
		// std::cout << std::endl;

		if (connections.find(nums[0]) == connections.end()) {
			std::vector<int> v;
			for (int i = 1; i < nums.size(); ++i) {
				v.push_back(nums[i]);
			}
			connections[nums[0]] = v;
		}
		else {
			for (int i = 1; i < nums.size(); ++i) {
				connections[nums[0]].push_back(nums[i]);
			}
		}
		for (int i = 1; i < nums.size(); ++i) {
			if (connections.find(nums[i]) == connections.end()) {
				std::vector<int> v;
				v.push_back(nums[0]);
				connections[nums[i]] = v;
			}
			else {
				connections[nums[i]].push_back(nums[0]);
			}
		}
	}

	//find corner
	int corner;
	for (auto it = connections.begin(); it != connections.end(); ++it) {
		if (it->second.size() == 2) {
			corner = it->first;
			break ;
		}
	}

	//build grid
	int x = 0;
	int y = 0;
	bool is_final = false;
	int d = 0;

	std::set<int> placed;

	grid[0][0] = corner;
	placed.insert(corner);
	while (!is_final) {
		d++;
		y = 0;
		x = d;
		// std::cout << "s: y=" << y << ", x=" << x << std::endl;
		for (int n : connections[grid[y][x - 1]]) {
			// std::cout << grid[y][x - 1] << ":" << n << std::endl;
			if (placed.find(n) == placed.end()) {
				if (connections[n].size() == 2) {
					is_final = true;
				}
				if (connections[n].size() < 4) {
					placed.insert(n);
					// std::cout << n << std::endl;
					grid[y][x] = n;
					break ;
				}
			}
		}
		y++;
		x--;
		while (x > 0) {
			// std::cout << "m1: y=" << y << ", x=" << x << std::endl;
			int fill = 0;
			for (int n : connections[grid[y][x - 1]]) {
				for (int m : connections[grid[y - 1][x]]) {
					if (placed.find(n) == placed.end() && m == n) {
						fill = m;
					}
				}
			}
			// std::cout << fill << std::endl;
			placed.insert(fill);
			grid[y][x] = fill;
			y++;
			x--;
			// std::cout << "m2: y=" << y << ", x=" << x << std::endl;
		}
		// std::cout << "e: y=" << y << ", x=" << x << std::endl;
		for (int n : connections[grid[y - 1][x]]) {
			if (placed.find(n) == placed.end()) {
				if (connections[n].size() == 2) {
					if (is_final != true) {
						std::cerr << "WTF!!!" << std::endl;
					}
					is_final = true;
				}
				if (connections[n].size() < 4) {
					placed.insert(n);
					// std::cout << n << std::endl;
					grid[y][x] = n;
					break ;
				}
			}
		}
	}
	int n = d;
	while (d > 0) {
		d--;
		y = n - d;
		x = n;
		// std::cout << "s2: y=" << y << ", x=" << x << std::endl;
		for (int n : connections[grid[y][x - 1]]) {
			if (placed.find(n) == placed.end()) {
				if (connections[n].size() == 2) {
					is_final = true;
				}
				if (connections[n].size() < 4) {
					placed.insert(n);
					// std::cout << n << std::endl;
					grid[y][x] = n;
					break ;
				}
			}
		}
		y++;
		x--;
		while (x > 0) {
			// std::cout << "m3: y=" << y << ", x=" << x << std::endl;
			int fill = 0;
			for (int n : connections[grid[y][x - 1]]) {
				for (int m : connections[grid[y - 1][x]]) {
					if (placed.find(n) == placed.end() && m == n) {
						fill = m;
					}
				}
			}
			// std::cout << fill << std::endl;
			placed.insert(fill);
			grid[y][x] = fill;
			y++;
			x--;
			// std::cout << "m4: y=" << y << ", x=" << x << std::endl;
		}
		// std::cout << "e2: y=" << y << ", x=" << x << std::endl;
		for (int n : connections[grid[y - 1][x]]) {
			if (placed.find(n) == placed.end()) {
				if (connections[n].size() == 2) {
					if (is_final != true) {
						std::cerr << "WTF!!!" << std::endl;
					}
					is_final = true;
				}
				if (connections[n].size() < 4) {
					placed.insert(n);
					// std::cout << n << std::endl;
					grid[y][x] = n;
					break ;
				}
			}
		}
	}

	// for (int y = 0; y < 100; ++y) {
	// 	for (int x = 0; x < 100; ++x) {
	// 		std::cout << std::setw(4) << grid[y][x] << " ";
	// 	}
	// 		std::cout << std::endl;
	// }
	int grid2[100][100];
	update_grid(grid, grid2);

	// The light with ID 1 goes at coordinates 47,30.
	// The light with ID 2 goes at coordinates 29,59.
	// The light with ID 3 goes at coordinates 56,35.
	//rotate
	//rotate + flip
	//rotate + other flip
	int x_2026 = 0;
	int y_2026 = 0;
	check_alignment(grid2, x_2026, y_2026);
	for (int i = 0; i < 4; ++i) {
		update_grid(grid, grid2);
		
		for(int j = 0; j < i; ++j) {
			rotate_grid(grid2, n);
			check_alignment(grid2, x_2026, y_2026);
		}
		flip_grid_horizontally(grid2, n);
		check_alignment(grid2, x_2026, y_2026);

		update_grid(grid, grid2);

		for(int j = 0; j < i; ++j) {
			rotate_grid(grid2, n);
			check_alignment(grid2, x_2026, y_2026);
		}
		flip_grid_horizontally(grid2, n);
		check_alignment(grid2, x_2026, y_2026);
	}
	std::cout << x_2026 << "," << y_2026 << std::endl;
}

int	main(void)
{
	//part1
	part1();
	//part2
	part2();
	return (0);
}