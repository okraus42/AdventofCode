#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <vector>
#include <deque>
#include <sstream>
#include <cmath>
#include <algorithm>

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

long long score(const std::vector<std::string>& lines) {
	int n = lines.size();
	int m = lines[0].size();
	long long score = 0;
	for (int y = 0; y < n; ++y) {
		for (int x = 0; x < m; ++x) {
			int value = 0;
			switch (lines[y][x]) {
				case '|': value = 2; break;
				case '-': value = 3; break;
				case 'F': value = 5; break;
				case '7': value = 7; break;
				case 'L': value = 11; break;
				case 'J': value = 13; break;
				default: break;
			}
			score += value * (1 + y + 1000 * x);
		}
	}
	return score;
}

long long score2(const std::vector<std::vector<int>>& maze) {
	int n = maze.size();
	int m = maze[0].size();
	long long score = 0;
	for (int y = 0; y < n; ++y) {
		for (int x = 0; x < m; ++x) {
			int value = 0;
			switch (maze[y][x]) {
				case 5: value = 2; break;
				case 10: value = 3; break;
				case 6: value = 5; break;
				case 12: value = 7; break;
				case 3: value = 11; break;
				case 9: value = 13; break;
				default: break;
			}
			score += value * (1 + y + 1000 * x);
		}
	}
	return score;
}

	// up 1
	// right 2
	// left 4
	// down 8

void	flood_visited(
	std::vector<std::vector<int>>& visited,
	const std::vector<std::vector<int>>& maze,
	int fill,
	int y,
	int x) {
	if (maze[y][x] == 0xF) {
		return ;
	}
	else if (visited[y][x] != 0) {
		return ;
	}
	else {
		visited[y][x] = fill;
		if (maze[y][x] & 1) {
			flood_visited(visited, maze, fill, y - 1, x);
		}
		if (maze[y][x] & 2) {
			flood_visited(visited, maze, fill, y, x + 1);
		}
		if (maze[y][x] & 4) {
			flood_visited(visited, maze, fill, y + 1, x);
		}
		if (maze[y][x] & 8) {
			flood_visited(visited, maze, fill, y, x - 1);
		}
	}
}

int opposite(int dir) {
	switch (dir) {
		case 1: return 4;
		case 2: return 8;
		case 4: return 1;
		case 8: return 2;
	}
	return 0;
}

bool compatible(int a, int b, int dir, int opposite) {
	return ((a & dir) != 0) == ((b & opposite) != 0);
}

std::vector<int> getDomain(int y, int x, const std::vector<std::vector<int>>& maze, const std::vector<std::vector<std::vector<int>>>& candidates)
{
	if (!candidates[y][x].empty())
		return candidates[y][x];

	return {maze[y][x]};
}

bool revise(std::vector<int>& a, const std::vector<int>& b, int dir, int opposite)
{
	std::vector<int> filtered;

	for (int tileA : a) {
		bool supported = false;

		for (int tileB : b) {
			if (compatible(tileA, tileB, dir, opposite)) {
				supported = true;
				break;
			}
		}

		if (supported)
			filtered.push_back(tileA);
	}

	if (filtered.size() == a.size())
		return false;

	a = filtered;
	return true;
}

struct Arc {
	int y, x, dir;
};

bool ac3 (std::vector<std::vector<int>>& maze, std::vector<std::vector<std::vector<int>>>& candidates, int n, int m)
{
	std::deque<Arc> q;
	for (int y = 0; y < n; ++y) {
		for (int x = 0; x < m; ++x) {
			if (candidates[y][x].empty())
				continue;

			q.push_back({y, x, 1}); // up
			q.push_back({y, x, 2}); // right
			q.push_back({y, x, 4}); // down
			q.push_back({y, x, 8}); // left
		}
	}

	while (!q.empty()) {
		Arc arc = q.front();
		q.pop_front();

		int y = arc.y;
		int x = arc.x;
		int dir = arc.dir;

		int ny = y;
		int nx = x;

		if (dir == 1)
			--ny;
		if (dir == 2)
			++nx;
		if (dir == 4)
				++ny;
		if (dir == 8)
			--nx;

		if (ny < 0 || ny >= n || nx < 0 || nx >= m)
			continue;

		if (candidates[y][x].empty())
			continue;

		std::vector<int> domainB = getDomain(ny, nx, maze, candidates);

		if (revise(candidates[y][x], domainB, dir, opposite(dir)))
		{
			if (candidates[y][x].empty())
				return false;

			if (candidates[y][x].size() == 1)
				maze[y][x] = candidates[y][x][0];

			if (x + 1 < m)
				q.push_back({y, x + 1, 8});
			if (y > 0)
				q.push_back({y - 1, x, 4});
			if (x > 0)
				q.push_back({y, x - 1, 2});
			if (y + 1 < n)
				q.push_back({y + 1, x, 1});
		}
	}

	return true;
}

bool isOneLoop(const std::vector<std::vector<int>>& maze, int n, int m)
{
	std::vector<std::vector<bool>> visited(n, std::vector<bool>(m, false));
	std::deque<std::pair<int, int>> q;

	int startY = -1;
	int startX = -1;
	int pipeCount = 0;

	for (int y = 0; y < n; ++y) {
		for (int x = 0; x < m; ++x) {
			if (maze[y][x] != 0) {
				++pipeCount;

				if (startY == -1) {
					startY = y;
					startX = x;
				}
			}
		}
	}

	if (startY == -1)
		return false;

	q.push_back({startY, startX});
	visited[startY][startX] = true;

	int visitedCount = 0;

	while (!q.empty()) {
		int y = q.front().first;
		int x = q.front().second;
		q.pop_front();

		++visitedCount;

		int mask = maze[y][x];

		if ((mask & 1) && y > 0 &&
			(maze[y - 1][x] & 4) &&
			!visited[y - 1][x]) {
			visited[y - 1][x] = true;
			q.push_back({y - 1, x});
		}
		if ((mask & 2) && x + 1 < m &&
			(maze[y][x + 1] & 8) &&
			!visited[y][x + 1]) {
			visited[y][x + 1] = true;
			q.push_back({y, x + 1});
		}
		if ((mask & 4) && y + 1 < n &&
			(maze[y + 1][x] & 1) &&
			!visited[y + 1][x]) {
			visited[y + 1][x] = true;
			q.push_back({y + 1, x});
		}
		if ((mask & 8) && x > 0 &&
			(maze[y][x - 1] & 2) &&
			!visited[y][x - 1]) {
			visited[y][x - 1] = true;
			q.push_back({y, x - 1});
		}
	}

	return visitedCount == pipeCount;
}

bool isDetermined(int y, int x, const std::vector<std::vector<int>>& maze, const std::vector<std::vector<std::vector<int>>>& candidates)
{
	if (candidates[y][x].empty())
		return maze[y][x] != 0;
	return candidates[y][x].size() == 1;
}

int determinedMask(int y, int x, const std::vector<std::vector<int>>& maze, const std::vector<std::vector<std::vector<int>>>& candidates)
{
	if (candidates[y][x].empty())
		return maze[y][x];
	return candidates[y][x][0];
}

bool hasPrematureCycle(const std::vector<std::vector<int>>& maze, const std::vector<std::vector<std::vector<int>>>& candidates, int n, int m)
{
	int totalPipeCells = 0;

	for (int y = 0; y < n; ++y) {
		for (int x = 0; x < m; ++x) {
			if (maze[y][x] != 0 || !candidates[y][x].empty())
				++totalPipeCells;
		}
	}

	std::vector<std::vector<bool>> visited(
		n, std::vector<bool>(m, false));

	int dy[4] = {-1, 0, 1, 0};
	int dx[4] = {0, 1, 0, -1};

	int dirBit[4] = {1, 2, 4, 8};
	int oppBit[4] = {4, 8, 1, 2};

	for (int y = 0; y < n; ++y) {
		for (int x = 0; x < m; ++x) {
			if (visited[y][x] ||
				!isDetermined(y, x, maze, candidates))
				continue;

			std::deque<std::pair<int, int>> q;
			q.push_back({y, x});
			visited[y][x] = true;

			int componentSize = 0;
			bool closed = true;

			while (!q.empty()) {
				int cy = q.front().first;
				int cx = q.front().second;
				q.pop_front();

				++componentSize;

				int mask = determinedMask(
					cy, cx, maze, candidates);

				for (int d = 0; d < 4; ++d) {
					if (!(mask & dirBit[d]))
						continue;

					int ny = cy + dy[d];
					int nx = cx + dx[d];
					if (ny < 0 || ny >= n || nx < 0 || nx >= m) {
						closed = false;
						continue;
					}
					if (!isDetermined(ny, nx, maze, candidates)) {
						closed = false;
						continue;
					}
					int neighborMask = determinedMask(
						ny, nx, maze, candidates);
					if (!(neighborMask & oppBit[d])) {
						closed = false;
						continue;
					}
					if (!visited[ny][nx]) {
						visited[ny][nx] = true;
						q.push_back({ny, nx});
					}
				}
			}
			if (closed && componentSize < totalPipeCells)
				return true;
		}
	}

	return false;
}

bool solve(std::vector<std::vector<int>>& maze, std::vector<std::vector<std::vector<int>>>& candidates, int n, int m)
{
	if (!ac3(maze, candidates, n, m))
		return false;

	if (hasPrematureCycle(maze, candidates, n, m))
		return false;

	int bestY = -1;
	int bestX = -1;
	int bestSize = 100;

	for (int y = 0; y < n; ++y) {
		for (int x = 0; x < m; ++x) {
			int size = candidates[y][x].size();

			if (size > 1 && size < bestSize) {
				bestSize = size;
				bestY = y;
				bestX = x;
			}
		}
	}

	if (bestY == -1)
		return isOneLoop(maze, n, m);

	std::vector<int> options = candidates[bestY][bestX];

	for (int tile : options) {
		std::vector<std::vector<int>> nextMaze = maze;
		std::vector<std::vector<std::vector<int>>> nextCandidates = candidates;

		nextCandidates[bestY][bestX] = {tile};
		nextMaze[bestY][bestX] = tile;

		if (solve(nextMaze, nextCandidates, n, m)) {
			maze = nextMaze;
			candidates = nextCandidates;
			return true;
		}
	}

	return false;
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
	std::vector<std::string> lines;
	std::string			line;
	// Read the file line by line
	while (std::getline(file, line)) {

		lines.push_back(line);
	}
	int n = lines.size();
	int m = lines[0].size();

	bool is_expanded = true;
	if (lines[0][0] == '.')
		lines[0][0] = 'F';
	if (lines[0][m - 1] == '.')
		lines[0][m - 1] = '7';
	if (lines[n - 1][0] == '.')
		lines[n - 1][0] = 'L';
	if (lines[n - 1][m - 1] == '.')
		lines[n - 1][m - 1] = 'J';
	while (is_expanded) {
		is_expanded = false;
		for (int y = 0; y < n; ++y) {
			for (int x = 0; x < m; ++x) {
				if (lines[y][x] == '.') {
					//top
					if (y == 0) {
						if (lines[y][x - 1] == '#' || lines[y][x - 1] == '7')
							lines[y][x] = 'F';
						else if (lines[y][x + 1] == '#' || lines[y][x + 1] == 'F')
							lines[y][x] = '7';
						else if (lines[y][x - 1] == '-' || lines[y][x - 1] == 'F') {
							if (lines[y][x + 1] == '-' || lines[y][x + 1] == '7')
								lines[y][x] = '-';
							else if (lines[y + 1][x] == '|' || lines[y + 1][x] == 'L' || lines[y + 1][x] == 'J')
								lines[y][x] = '7';
						}
						else if (lines[y][x + 1] == '-' || lines[y][x + 1] == '7') {
							if (lines[y + 1][x] == '|' || lines[y + 1][x] == 'L' || lines[y + 1][x] == 'J')
								lines[y][x] = 'F';
						}
						if (lines[y + 1][x] == '-' || lines[y + 1][x] == '7' || lines[y + 1][x] == 'F')
							lines[y][x] = '-';
					}
					//bottom
					else if (y == n - 1) {
						// std::cout << "bottom" << std::endl;
						if (lines[y][x - 1] == '#' || lines[y][x - 1] == 'J')
							lines[y][x] = 'L';
						else if (lines[y][x + 1] == '#' || lines[y][x + 1] == 'L')
							lines[y][x] = 'J';
						else if (lines[y][x - 1] == '-' || lines[y][x - 1] == 'L') {
							if (lines[y][x + 1] == '-' || lines[y][x + 1] == 'J')
								lines[y][x] = '-';
							else if (lines[y - 1][x] == '|' || lines[y - 1][x] == '7' || lines[y - 1][x] == 'F')
								lines[y][x] = 'J';
						}
						else if (lines[y][x + 1] == '-' || lines[y][x + 1] == 'J') {
							if (lines[y - 1][x] == '|' || lines[y - 1][x] == '7' || lines[y - 1][x] == 'F')
								lines[y][x] = 'L';
						}
						if (lines[y - 1][x] == '-' || lines[y - 1][x] == 'L' || lines[y - 1][x] == 'J')
							lines[y][x] = '-';
					}
					// left
					else if (x == 0) {
						// std::cout << "left" << std::endl;
						if (lines[y - 1][x] == '#' || lines[y - 1][x] == 'L')
							lines[y][x] = 'F';
						else if (lines[y + 1][x] == '#' || lines[y + 1][x] == 'F')
							lines[y][x] = 'L';
						else if (lines[y - 1][x] == '|' || lines[y - 1][x] == 'F') {
							if (lines[y + 1][x] == '|' || lines[y + 1][x] == 'L')
								lines[y][x] = '|';
							else if (lines[y][x + 1] == '-' || lines[y][x + 1] == '7' || lines[y][x + 1] == 'J')
								lines[y][x] = 'L';
						}
						else if (lines[y + 1][x] == '|' || lines[y + 1][x] == 'L') {
							if (lines[y][x + 1] == '-' || lines[y][x + 1] == '7' || lines[y][x + 1] == 'J')
								lines[y][x] = 'F';
						}
						if (lines[y][x + 1] == '|' || lines[y][x + 1] == 'L' || lines[y][x + 1] == 'F')
							lines[y][x] = '|';
					}
					// right
					else if (x == m - 1) {
						// std::cout << "right" << std::endl;
						if (lines[y - 1][x] == '#' || lines[y - 1][x] == 'J')
							lines[y][x] = '7';
						else if (lines[y + 1][x] == '#' || lines[y + 1][x] == '7')
							lines[y][x] = 'J';
						else if (lines[y - 1][x] == '|' || lines[y - 1][x] == '7') {
							if (lines[y + 1][x] == '|' || lines[y + 1][x] == 'J')
								lines[y][x] = '|';
							else if (lines[y][x - 1] == '-' || lines[y][x - 1] == 'F' || lines[y][x - 1] == 'L')
								lines[y][x] = 'J';
						}
						else if (lines[y + 1][x] == '|' || lines[y + 1][x] == 'J') {
							if (lines[y][x - 1] == '-' || lines[y][x - 1] == 'F' || lines[y][x - 1] == 'L')
								lines[y][x] = '7';
						}
						if (lines[y][x - 1] == '|' || lines[y][x - 1] == '7' || lines[y][x - 1] == 'J')
							lines[y][x] = '|';
					}
					// middle
					else {
						// std::cout << "middle" << std::endl;
						int up = 0;
						int down = 0;
						int left = 0;
						int right = 0;
						if (lines[y - 1][x] == '|' || lines[y - 1][x] == '7' || lines[y - 1][x] == 'F')
							up = 1;
						else if (lines[y - 1][x] == '#' || lines[y - 1][x] == '-' || lines[y - 1][x] == 'L'|| lines[y - 1][x] == 'J')
							up = -1;
						if (lines[y + 1][x] == '|' || lines[y + 1][x] == 'J' || lines[y + 1][x] == 'L')
							down = 1;
						else if (lines[y + 1][x] == '#' || lines[y + 1][x] == '-' || lines[y + 1][x] == 'F'|| lines[y + 1][x] == '7')
							down = -1;
						if (lines[y][x - 1] == '-' || lines[y][x - 1] == 'L' || lines[y][x - 1] == 'F')
							left = 1;
						else if (lines[y][x - 1] == '#' || lines[y][x - 1] == '|' || lines[y][x - 1] == '7'|| lines[y][x - 1] == 'J')
							left = -1;
						if (lines[y][x + 1] == '-' || lines[y][x + 1] == '7' || lines[y][x + 1] == 'J')
							right = 1;
						else if (lines[y][x + 1] == '#' || lines[y][x + 1] == '|' || lines[y][x + 1] == 'L'|| lines[y][x + 1] == 'F')
							right = -1;
						if (up == 1 && left == 1)
							lines[y][x] = 'J';
						else if (up == 1 && down == 1)
							lines[y][x] = '|';
						else if (up == 1 && right == 1)
							lines[y][x] = 'L';
						else if (left == 1 && down == 1)
							lines[y][x] = '7';
						else if (left == 1 && right == 1)
							lines[y][x] = '-';
						else if (down == 1 && right == 1)
							lines[y][x] = 'F';
						if (up == -1 && left == -1)
							lines[y][x] = 'F';
						else if (up == -1 && down == -1)
							lines[y][x] = '-';
						else if (up == -1 && right == -1)
							lines[y][x] = '7';
						else if (left == -1 && down == -1)
							lines[y][x] = 'L';
						else if (left == -1 && right == -1)
							lines[y][x] = '|';
						else if (down == -1 && right == -1)
							lines[y][x] = 'J';
						// std::cout << y << ":" << x << std::endl;
						// std::cout << up << " " << down << " " << left << " " << right << " " <<std::endl;
						// for (std::string& line : lines) {
						// 	std::cout << line << std::endl;
						// }
						// std::cout << "        " << std::endl;
					}
					if (lines[y][x] != '.')
						is_expanded = true;
				}
			}
		}
		// for (std::string& line : lines) {
		// 	std::cout << line << std::endl;
		// }
		// std::cout << "        " << std::endl;
	}
	// for (std::string& line : lines) {
	// 	std::cout << line << std::endl;
	// }
	result = score(lines);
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


	std::vector<std::string> lines;
	std::string			line;
	// Read the file line by line
	while (std::getline(file, line)) {
		lines.push_back(line);
	}
	int n = lines.size();
	int m = lines[0].size();

	bool is_expanded = true;
	if (lines[0][0] == '.')
		lines[0][0] = 'F';
	if (lines[0][m - 1] == '.')
		lines[0][m - 1] = '7';
	if (lines[n - 1][0] == '.')
		lines[n - 1][0] = 'L';
	if (lines[n - 1][m - 1] == '.')
		lines[n - 1][m - 1] = 'J';
	while (is_expanded) {
		is_expanded = false;
		for (int y = 0; y < n; ++y) {
			for (int x = 0; x < m; ++x) {
				if (lines[y][x] == '.') {
					//top
					if (y == 0) {
						if (lines[y][x - 1] == '#' || lines[y][x - 1] == '7')
							lines[y][x] = 'F';
						else if (lines[y][x + 1] == '#' || lines[y][x + 1] == 'F')
							lines[y][x] = '7';
						else if (lines[y][x - 1] == '-' || lines[y][x - 1] == 'F') {
							if (lines[y][x + 1] == '-' || lines[y][x + 1] == '7')
								lines[y][x] = '-';
							else if (lines[y + 1][x] == '|' || lines[y + 1][x] == 'L' || lines[y + 1][x] == 'J')
								lines[y][x] = '7';
						}
						else if (lines[y][x + 1] == '-' || lines[y][x + 1] == '7') {
							if (lines[y + 1][x] == '|' || lines[y + 1][x] == 'L' || lines[y + 1][x] == 'J')
								lines[y][x] = 'F';
						}
						if (lines[y + 1][x] == '-' || lines[y + 1][x] == '7' || lines[y + 1][x] == 'F')
							lines[y][x] = '-';
					}
					//bottom
					else if (y == n - 1) {
						// std::cout << "bottom" << std::endl;
						if (lines[y][x - 1] == '#' || lines[y][x - 1] == 'J')
							lines[y][x] = 'L';
						else if (lines[y][x + 1] == '#' || lines[y][x + 1] == 'L')
							lines[y][x] = 'J';
						else if (lines[y][x - 1] == '-' || lines[y][x - 1] == 'L') {
							if (lines[y][x + 1] == '-' || lines[y][x + 1] == 'J')
								lines[y][x] = '-';
							else if (lines[y - 1][x] == '|' || lines[y - 1][x] == '7' || lines[y - 1][x] == 'F')
								lines[y][x] = 'J';
						}
						else if (lines[y][x + 1] == '-' || lines[y][x + 1] == 'J') {
							if (lines[y - 1][x] == '|' || lines[y - 1][x] == '7' || lines[y - 1][x] == 'F')
								lines[y][x] = 'L';
						}
						if (lines[y - 1][x] == '-' || lines[y - 1][x] == 'L' || lines[y - 1][x] == 'J')
							lines[y][x] = '-';
					}
					// left
					else if (x == 0) {
						// std::cout << "left" << std::endl;
						if (lines[y - 1][x] == '#' || lines[y - 1][x] == 'L')
							lines[y][x] = 'F';
						else if (lines[y + 1][x] == '#' || lines[y + 1][x] == 'F')
							lines[y][x] = 'L';
						else if (lines[y - 1][x] == '|' || lines[y - 1][x] == 'F') {
							if (lines[y + 1][x] == '|' || lines[y + 1][x] == 'L')
								lines[y][x] = '|';
							else if (lines[y][x + 1] == '-' || lines[y][x + 1] == '7' || lines[y][x + 1] == 'J')
								lines[y][x] = 'L';
						}
						else if (lines[y + 1][x] == '|' || lines[y + 1][x] == 'L') {
							if (lines[y][x + 1] == '-' || lines[y][x + 1] == '7' || lines[y][x + 1] == 'J')
								lines[y][x] = 'F';
						}
						if (lines[y][x + 1] == '|' || lines[y][x + 1] == 'L' || lines[y][x + 1] == 'F')
							lines[y][x] = '|';
					}
					// right
					else if (x == m - 1) {
						// std::cout << "right" << std::endl;
						if (lines[y - 1][x] == '#' || lines[y - 1][x] == 'J')
							lines[y][x] = '7';
						else if (lines[y + 1][x] == '#' || lines[y + 1][x] == '7')
							lines[y][x] = 'J';
						else if (lines[y - 1][x] == '|' || lines[y - 1][x] == '7') {
							if (lines[y + 1][x] == '|' || lines[y + 1][x] == 'J')
								lines[y][x] = '|';
							else if (lines[y][x - 1] == '-' || lines[y][x - 1] == 'F' || lines[y][x - 1] == 'L')
								lines[y][x] = 'J';
						}
						else if (lines[y + 1][x] == '|' || lines[y + 1][x] == 'J') {
							if (lines[y][x - 1] == '-' || lines[y][x - 1] == 'F' || lines[y][x - 1] == 'L')
								lines[y][x] = '7';
						}
						if (lines[y][x - 1] == '|' || lines[y][x - 1] == '7' || lines[y][x - 1] == 'J')
							lines[y][x] = '|';
					}
					// middle
					else {
						// std::cout << "middle" << std::endl;
						int up = 0;
						int down = 0;
						int left = 0;
						int right = 0;
						if (lines[y - 1][x] == '|' || lines[y - 1][x] == '7' || lines[y - 1][x] == 'F')
							up = 1;
						else if (lines[y - 1][x] == '#' || lines[y - 1][x] == '-' || lines[y - 1][x] == 'L'|| lines[y - 1][x] == 'J')
							up = -1;
						if (lines[y + 1][x] == '|' || lines[y + 1][x] == 'J' || lines[y + 1][x] == 'L')
							down = 1;
						else if (lines[y + 1][x] == '#' || lines[y + 1][x] == '-' || lines[y + 1][x] == 'F'|| lines[y + 1][x] == '7')
							down = -1;
						if (lines[y][x - 1] == '-' || lines[y][x - 1] == 'L' || lines[y][x - 1] == 'F')
							left = 1;
						else if (lines[y][x - 1] == '#' || lines[y][x - 1] == '|' || lines[y][x - 1] == '7'|| lines[y][x - 1] == 'J')
							left = -1;
						if (lines[y][x + 1] == '-' || lines[y][x + 1] == '7' || lines[y][x + 1] == 'J')
							right = 1;
						else if (lines[y][x + 1] == '#' || lines[y][x + 1] == '|' || lines[y][x + 1] == 'L'|| lines[y][x + 1] == 'F')
							right = -1;
						if (up == 1 && left == 1)
							lines[y][x] = 'J';
						else if (up == 1 && down == 1)
							lines[y][x] = '|';
						else if (up == 1 && right == 1)
							lines[y][x] = 'L';
						else if (left == 1 && down == 1)
							lines[y][x] = '7';
						else if (left == 1 && right == 1)
							lines[y][x] = '-';
						else if (down == 1 && right == 1)
							lines[y][x] = 'F';
						if (up == -1 && left == -1)
							lines[y][x] = 'F';
						else if (up == -1 && down == -1)
							lines[y][x] = '-';
						else if (up == -1 && right == -1)
							lines[y][x] = '7';
						else if (left == -1 && down == -1)
							lines[y][x] = 'L';
						else if (left == -1 && right == -1)
							lines[y][x] = '|';
						else if (down == -1 && right == -1)
							lines[y][x] = 'J';
					}
					if (lines[y][x] != '.')
						is_expanded = true;
				}
			}
		}
		// for (std::string& line : lines) {
		// 	std::cout << line << std::endl;
		// }
		// std::cout << "        " << std::endl;
	}

	for (std::string& line : lines) {
		std::cout << line << std::endl;
	}

	std::deque<std::pair<int, int>> queue;
	std::vector<std::vector<int>> visited;
	std::vector<std::vector<int>> maze;

	// up 1
	// right 2
	// down 4
	// left 8

	for (int i = 0; i < n; i++) {
		std::vector<int> v(m, 0);
			visited.push_back(v);
		std::vector<int> mm;
		for (int j = 0; j < m; j++) {
			int n = 0;
			switch (lines[i][j]) {
				case '.': n = 15; queue.push_back({i, j}); break ;
				case 'L': n = 1 | 2; break ;
				case '|': n = 1 | 4; break ;
				case 'J': n = 1 | 8; break ;
				case 'F': n = 2 | 4; break ;
				case '-': n = 2 | 8; break ;
				case '7': n = 4 | 8; break ;
				default: break;
			}
			mm.push_back(n);
		}
		maze.push_back(mm);
	}

	for (int y = 0; y < n; ++y) {
		for (int x = 0; x < m; ++x) {
			std::cout << visited[y][x];
		}
		std::cout << std::endl;
	}
	for (int y = 0; y < n; ++y) {
		for (int x = 0; x < m; ++x) {
			std::cout << std::hex << maze[y][x];
		}
		std::cout << std::dec << std::endl;
	}
	std::cout << queue.size() <<std::endl;

	for (auto p : queue) {
		std::cout << p.first << ":" << p.second << std::endl;
	}

	const std::vector<int> possibleTiles = {3, 5, 9, 6, 10, 12};

	std::vector<std::vector<std::vector<int>>> candidates(n, std::vector<std::vector<int>>(m));

	for (int y = 0; y < n; ++y) {
		for (int x = 0; x < m; ++x) {
			if (lines[y][x] != '.')
				continue;

			for (int tile : possibleTiles) {
				if (y == 0 && (tile & 1))
					continue;
				if (x == m - 1 && (tile & 2))
					continue;
				if (y == n - 1 && (tile & 4))
					continue;
				if (x == 0 && (tile & 8))
					continue;
				candidates[y][x].push_back(tile);
			}
		}
	}

	if (!ac3(maze, candidates, n, m)) {
		std::cout << "Contradiction!" << std::endl;
	}

	if (!solve(maze, candidates, n, m)) {
		std::cout << "No solution!" << std::endl;
		return;
	}

	int y = 0;
	int x = 0;
	while (maze[y][x] == 0 || maze[y][x] == 0xF)
		++x;
	flood_visited(visited, maze, 1, y, x);

	for (int y = 0; y < n; ++y) {
		for (int x = 0; x < m; ++x) {
			switch (maze[y][x]) {
				case 3: std::cout << "L"; break ;
				case 5: std::cout << "|"; break ;
				case 9: std::cout << "J"; break ;
				case 6: std::cout << "F"; break ;
				case 10: std::cout << "-"; break ;
				case 12: std::cout << "7"; break ;
			}
		}
		std::cout << std::dec << std::endl;
	}
	for (int y = 0; y < n; ++y) {
		for (int x = 0; x < m; ++x) {
			std::cout << visited[y][x];
		}
		std::cout << std::endl;
	}
	result = score2(maze);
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