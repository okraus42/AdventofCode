#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <vector>
#include <set>
#include <map>
#include <queue>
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

const long long MAZE_MAX = LLONG_MAX / 4;
const long long MAX_DEPTH = 10;

enum e_direction {
	NORTH = 0,
	EAST  = 1,
	SOUTH = 2,
	WEST  = 3
};

typedef struct s_point {
	int y;
	int x;
} t_point;


typedef struct s_edge {
	int			to;
	long long	weight;
} t_edge;

typedef struct s_door_distances {
	long long	dist[4][4];
} t_door_distances;

typedef struct s_maze_schematic {
	char				label;             // T
	int					size;              // 5 or 19
	char				schematic[19][19]; //Tt2...
	char				diagram[19][19];   //##.##
	t_door_distances	dd;
} t_maze_schematic;

t_point get_door(int direction, int size)
{
	int mid = size / 2;

	switch (direction)
	{
		case NORTH: return {0, mid};
		case EAST:  return {mid, size - 1};
		case SOUTH: return {size - 1, mid};
		case WEST:  return {mid, 0};
	}

	return {-1, -1};
}

void	bfs_from_door(t_maze_schematic& ms, int source)
{
	const int dy[4] = {-1, 0, 1, 0};
	const int dx[4] = {0, 1, 0, -1};

	long long distances[19][19];

	for (int y = 0; y < ms.size; ++y)
		for (int x = 0; x < ms.size; ++x)
			distances[y][x] = MAZE_MAX;

	t_point start = get_door(source, ms.size);

	if (ms.diagram[start.y][start.x] != '.')
		std::cerr << "WTH!?" << std::endl;

	std::queue<t_point> q;

	distances[start.y][start.x] = 0;
	q.push(start);

	while (!q.empty())
	{
		t_point p = q.front();
		q.pop();

		for (int d = 0; d < 4; ++d)
		{
			int ny = p.y + dy[d];
			int nx = p.x + dx[d];

			if (ny < 0 || ny >= ms.size ||
				nx < 0 || nx >= ms.size)
				continue;
			if (ms.diagram[ny][nx] != '.')
				continue;
			if (distances[ny][nx] != LLONG_MAX / 4)
				continue;
			distances[ny][nx] = distances[p.y][p.x] + 1;
			q.push({ny, nx});
		}
	}

	for (int target = 0; target < 4; ++target)
	{
		t_point door = get_door(target, ms.size);
		// std::cout << ms.label << "[" << source << "]" << "[" << target << "] = " << distances[door.y][door.x] << std::endl;
		ms.dd.dist[source][target] = distances[door.y][door.x];
	}
}

void	init_dd (t_maze_schematic& ms) {
	for (int i = 0; i < 4; ++i)
		for (int j = 0; j < 4; ++j)
			ms.dd.dist[i][j] = MAZE_MAX;
	for (int source = 0; source < 4; ++source)
		bfs_from_door(ms, source);
}

int get_node_id(int y, int x, int direction, int size) {
	return (y * size + x) * 4 + direction;
}

void populate_child_dd(int room_id, int depth, t_maze_schematic mazes[], int label2id[], t_door_distances recursive_dd[][MAX_DEPTH], t_door_distances child_dd[19][19]) {
	int size = mazes[room_id].size;

	for (int y = 0; y < size; ++y)
	{
		for (int x = 0; x < size; ++x)
		{
			char child_label = mazes[room_id].schematic[y][x];

			int child_id = label2id[(unsigned char)child_label];

			child_dd[y][x] = recursive_dd[child_id][depth - 1];
		}
	}
}

void compress_child_dd(int size, const t_door_distances child_dd[19][19], t_door_distances& parent_dd) {
	const long long INF = LLONG_MAX / 4;
	int node_count = size * size * 4;
	std::vector<std::vector<t_edge>> graph(node_count);

	for (int y = 0; y < size; ++y) {
		for (int x = 0; x < size; ++x) {
			for (int from = 0; from < 4; ++from) {
				for (int to = 0; to < 4; ++to) {
					if (from == to)
						continue;

					long long weight = child_dd[y][x].dist[from][to];

					if (weight == INF)
						continue;

					int from_node = get_node_id(y, x, from, size);
					int to_node   = get_node_id(y, x, to, size);

					graph[from_node].push_back({to_node, weight});
				}
			}
		}
	}
	for (int y = 0; y < size; ++y) {
		for (int x = 0; x < size; ++x) {
			if (x + 1 < size) {
				int east_node = get_node_id(y, x, EAST, size);
				int west_node = get_node_id(y, x + 1, WEST, size);

				graph[east_node].push_back({west_node, 1});
				graph[west_node].push_back({east_node, 1});
			}
			if (y + 1 < size) {
				int south_node = get_node_id(y, x, SOUTH, size);
				int north_node = get_node_id(y + 1, x, NORTH, size);

				graph[south_node].push_back({north_node, 1});
				graph[north_node].push_back({south_node, 1});
			}
		}
	}

	int mid = size / 2;
	int door_y[4] = {0, mid, size - 1, mid};
	int door_x[4] = {mid, size - 1, mid, 0};

	// Dijkstra !!!
	for (int source = 0; source < 4; ++source) {
		for (int target = 0; target < 4; ++target)
			parent_dd.dist[source][target] = INF;

		int start_node = get_node_id(door_y[source], door_x[source], source, size);
		std::vector<long long> distances(node_count, INF);
		std::priority_queue<std::pair<long long, int>, std::vector<std::pair<long long, int>>, std::greater<std::pair<long long, int>>> pq;

		distances[start_node] = 0;
		pq.push({0, start_node});

		while (!pq.empty()) {
			long long current_dist = pq.top().first;
			int current_node = pq.top().second;
			pq.pop();

			if (current_dist != distances[current_node])
				continue;

			for (const t_edge& edge : graph[current_node]) {
				if (current_dist > INF - edge.weight)
					continue;

				long long new_dist = current_dist + edge.weight;

				if (new_dist < distances[edge.to]) {
					distances[edge.to] = new_dist;
					pq.push({new_dist, edge.to});
				}
			}
		}

		// Extract distances to the other parent doorways
		for (int target = 0; target < 4; ++target) {
			int target_node = get_node_id(door_y[target], door_x[target], target, size);

			parent_dd.dist[source][target] = distances[target_node];
		}
	}
}


void	part1() {
	long long	result = 0;
	std::ifstream file("input.txt");
	// Check if the file is open
	if (!file.is_open()) {
		std::cerr << "Could not open the file!" << std::endl;
		return ;
	}

	t_maze_schematic	mazes[42];

	// Read the file line by line
	std::vector<std::string> lines;
	std::string			line;
	// Read the file line by line
	while (std::getline(file, line)) {
		// std::cout << line << std::endl;  // Print each line to the console
		lines.push_back(line);
	}

	int n = lines.size();
	int m = 0;
	int id2label[256] = {0};
	int label2id[256] = {0};
	for (int i = 0; i < n; i++) {
		char c = lines[i][6];
		t_maze_schematic ms;
		ms.label = c;

		i +=2;
		int j = 0;
		while (lines[i].size() > 2) {
			ms.size = lines[i].size();
			for (int k = 0; k < lines[i].size(); k++)
				ms.schematic[j][k] = lines[i][k];
			++i;
			++j;
		}
		++i;
		j = 0;
		while (lines[i].size() > 2) {
			for (int k = 0; k < lines[i].size(); k++)
				ms.diagram[j][k] = lines[i][k];
			++i;
			++j;
		}
		++i;
		id2label[m] = c;
		label2id[c] = m;
		mazes[m++] = ms;
	}

	for (int i = 0; i < m; i++) {
		init_dd(mazes[i]);
	}
	
	t_door_distances recursive_dd[42][MAX_DEPTH];
	for (int i = 0; i < m; ++i)
		recursive_dd[i][0] = mazes[i].dd;

	// Calculate recursive distance matrices.
	for (int depth = 1; depth < MAX_DEPTH; ++depth) {
		for (int room_id = 0; room_id < m; ++room_id) {
			t_door_distances child_dd[19][19];

			populate_child_dd(room_id, depth, mazes, label2id, recursive_dd, child_dd);
			compress_child_dd(mazes[room_id].size, child_dd, recursive_dd[room_id][depth]);
		}
	}


	for (int depth = 0; depth < MAX_DEPTH; ++depth) {
		long long steps = recursive_dd[label2id['T']][depth].dist[EAST][WEST];

		printf("Depth %d: %lld steps\n", depth, steps);
	}
	result = recursive_dd[label2id['T']][MAX_DEPTH - 1].dist[EAST][WEST];
	file.close();
	std::cout << result << std::endl;
}

int	main(void) {
	//part1
	part1();
	return (0);
}