#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <vector>
#include <set>
#include <queue>
#include <cstdlib>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

struct Node
{
	int				id;
	std::set<int>	links;
};

static int str_to_int(const std::string& str)
{
    std::stringstream ss(str);
    int value;

    ss >> value;

    if (ss.fail() || !ss.eof())
        throw std::runtime_error("Invalid integer conversion");

    return value;
}

static int	extract_num(std::string s, std::size_t start)
{
	std::size_t	length;

	length = 0;
	while (start + length < s.size() && s[start + length] >= '0' && s[start + length] <= '9')
		length++;
	return (str_to_int(s.substr(start, length)));
}

static void	link_nodes(int first, int second, std::map<int, Node> &map)
{
	map[first].links.insert(second);
	map[second].id = second;
	map[second].links.insert(first);
}

static void parse_node(std::string s, std::map<int, Node> &map)
{
	int			id;
	int			link_id;
	std::size_t	f_pos;
	std::size_t	comma_pos;

	id = extract_num(s, 0);
	map[id].id = id;
	f_pos = s.find('-');
	if (f_pos == s.npos)
		throw std::runtime_error("Invalid node connection");
	f_pos++;
	if (f_pos == s.size())
		throw std::runtime_error("Invalid node connection");
	while (true)
	{
		link_id = extract_num(s, f_pos);
		link_nodes(id, link_id, map);
		comma_pos = s.find(',', f_pos);
		if (comma_pos == s.npos)
			break;
		f_pos = comma_pos + 1;
		if (f_pos == s.size())
			throw std::runtime_error("Invalid node connection");
	}
}

static std::map<int, int> get_distances(
	const std::map<int, Node> &nodes, int start)
{
	std::map<int, int>			distances;
	std::queue<int>				pending;
	std::map<int, Node>::const_iterator	node_it;
	std::set<int>::const_iterator		link_it;

	distances[start] = 0;
	pending.push(start);
	while (!pending.empty())
	{
		int current = pending.front();
		pending.pop();
		node_it = nodes.find(current);
		if (node_it == nodes.end())
			throw std::runtime_error("Map contains a connection to an unknown node");
		for (link_it = node_it->second.links.begin();
			link_it != node_it->second.links.end(); ++link_it)
		{
			if (distances.find(*link_it) == distances.end())
			{
				distances[*link_it] = distances[current] + 1;
				pending.push(*link_it);
			}
		}
	}
	return distances;
}

static std::string center_label(int id, int width)
{
	std::ostringstream	stream;
	std::string			label;
	std::string			cell(width, ' ');

	stream << id;
	label = stream.str();
	if (label.size() > static_cast<std::size_t>(width))
		throw std::runtime_error("Node ID does not fit in the map");
	cell.replace((width - label.size()) / 2, label.size(), label);
	return cell;
}

static void print_map(const std::map<int, Node> &nodes)
{
	std::vector<int>				corners;
	std::map<int, int>				distances;
	std::map<int, int>				from_x_corner;
	std::map<int, int>				from_y_corner;
	std::map<int, std::pair<int, int> >	positions;
	std::vector<std::vector<int> >		grid;
	std::vector<std::vector<bool> >		occupied;
	std::map<int, Node>::const_iterator	node_it;
	std::map<int, int>::const_iterator	distance_it;
	std::vector<int>::const_iterator		corner_it;
	std::vector<int>				other_corners;
	int								origin;
	int								opposite;
	int								diameter;
	int								width;
	int								height;
	int								x;
	int								y;
	int								cell_width;
	int								line_width;

	if (nodes.empty())
		return ;
	if (nodes.size() == 1 && nodes.begin()->second.links.empty())
	{
		std::cout << nodes.begin()->first << std::endl;
		return ;
	}
	for (node_it = nodes.begin(); node_it != nodes.end(); ++node_it)
	{
		if (node_it->second.links.size() == 2)
			corners.push_back(node_it->first);
	}
	if (corners.size() != 4)
		throw std::runtime_error("Map is not a rectangular grid");
	origin = corners[0];
	distances = get_distances(nodes, origin);
	if (distances.size() != nodes.size())
		throw std::runtime_error("Map contains disconnected nodes");
	opposite = origin;
	diameter = -1;
	for (corner_it = corners.begin(); corner_it != corners.end(); ++corner_it)
	{
		if (distances[*corner_it] > diameter)
		{
			diameter = distances[*corner_it];
			opposite = *corner_it;
		}
	}
	for (corner_it = corners.begin(); corner_it != corners.end(); ++corner_it)
	{
		if (*corner_it != origin && *corner_it != opposite)
			other_corners.push_back(*corner_it);
	}
	if (other_corners.size() != 2
		|| distances[other_corners[0]] + distances[other_corners[1]] != diameter)
		throw std::runtime_error("Map is not a rectangular grid");
	from_x_corner = get_distances(nodes, other_corners[0]);
	from_y_corner = get_distances(nodes, other_corners[1]);
	width = distances[other_corners[0]] + 1;
	height = distances[other_corners[1]] + 1;
	grid.assign(height, std::vector<int>(width));
	occupied.assign(height, std::vector<bool>(width, false));
	for (node_it = nodes.begin(); node_it != nodes.end(); ++node_it)
	{
		distance_it = distances.find(node_it->first);
		if (distance_it == distances.end())
			throw std::runtime_error("Map contains disconnected nodes");
		x = distance_it->second - from_x_corner[node_it->first] + width - 1;
		y = distance_it->second - from_y_corner[node_it->first] + height - 1;
		if (x % 2 != 0 || y % 2 != 0)
			throw std::runtime_error("Map is not a rectangular grid");
		x /= 2;
		y /= 2;
		if (x < 0 || x >= width || y < 0 || y >= height
			|| occupied[y][x])
			throw std::runtime_error("Map is not a rectangular grid");
		occupied[y][x] = true;
		grid[y][x] = node_it->first;
		positions[node_it->first] = std::make_pair(x, y);
	}
	for (y = 0; y < height; ++y)
	{
		for (x = 0; x < width; ++x)
		{
			if (!occupied[y][x])
				throw std::runtime_error("Map is not a rectangular grid");
			node_it = nodes.find(grid[y][x]);
			if (x + 1 < width
				&& node_it->second.links.find(grid[y][x + 1])
					== node_it->second.links.end())
				throw std::runtime_error("Map is not a rectangular grid");
			if (y + 1 < height
				&& node_it->second.links.find(grid[y + 1][x])
					== node_it->second.links.end())
				throw std::runtime_error("Map is not a rectangular grid");
			for (std::set<int>::const_iterator link_it
				= node_it->second.links.begin();
				link_it != node_it->second.links.end(); ++link_it)
			{
				std::map<int, std::pair<int, int> >::const_iterator position_it
					= positions.find(*link_it);
				if (position_it == positions.end()
					|| (std::abs(positions[grid[y][x]].first
							- position_it->second.first)
						+ std::abs(positions[grid[y][x]].second
							- position_it->second.second) != 1))
					throw std::runtime_error("Map is not a rectangular grid");
			}
		}
	}
	cell_width = 1;
	for (node_it = nodes.begin(); node_it != nodes.end(); ++node_it)
	{
		std::ostringstream stream;
		stream << node_it->first;
		if (static_cast<int>(stream.str().size()) > cell_width)
			cell_width = static_cast<int>(stream.str().size());
	}
	if (cell_width % 2 == 0)
		cell_width++;
	line_width = width * cell_width + (width - 1) * (cell_width + 1);
	for (y = 0; y < height; ++y)
	{
		for (x = 0; x < width; ++x)
		{
			std::cout << center_label(grid[y][x], cell_width);
			if (x + 1 < width)
				std::cout << std::string(cell_width + 1, '-');
		}
		std::cout << std::endl;
		if (y + 1 < height)
		{
			std::string vertical_line(line_width, ' ');
			for (x = 0; x < width; ++x)
				vertical_line[x * (2 * cell_width + 1) + cell_width / 2] = '|';
			std::cout << vertical_line << std::endl;
		}
	}
}

int main(int ac, char **av)
{
	std::ifstream		file;
	std::string			line;
	int					total;
	std::map<int, Node>	nodes;

	if (ac != 2)
		return 1;
	file.open(av[1]);
	if (!file.good())
		return 1;
	total = 0;
	nodes.clear();
	while (std::getline(file, line))
	{
		if (line.empty())
			continue ;
		parse_node(line, nodes);
	}
	print_map(nodes);

	std::cout << "total: " << total << std::endl;
	return 0;
}
