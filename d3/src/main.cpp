#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <cmath>

std::pair<int, int>	compute_corner(const std::pair<int, int>& pA, const std::pair<int, int>& pC, int sign)
{
	return (std::make_pair(
		(pA.first + pC.first + sign * (pC.second - pA.second)) / 2,
		(pA.second + pC.second - sign * (pC.first - pA.first)) / 2
	));
};

bool	valid_corner(const std::pair<int, int>& pA, const std::pair<int, int>& pC, int sign)
{
	if ((pA.first + pC.first + sign * (pC.second - pA.second)) % 2)
		return (false);
	if ((pA.second + pC.second - sign * (pC.first - pA.first)) % 2)
		return (false);
	return (true);
}

void	count_squares(
	const std::set<std::pair<int, int> > &map,
	std::pair<int, int> size
)
{
	int					straight;
	int					rotated;
	std::pair<int, int>	pA;
	std::pair<int, int> pC;
	straight = 0;
	rotated = 0;
	for (pA.first = 0; pA.first < size.first; pA.first++)
	{
		for (pA.second = 0; pA.second < size.second; pA.second++)
		{
			for (pC.first = pA.first + 1; pC.first < size.first; pC.first++)
			{
				for (pC.second = pA.second; pC.second < size.second; pC.second++)
				{
					if (!valid_corner(pA, pC, 1))
						continue;
					if (!valid_corner(pA, pC, -1))
						continue;

					std::pair<int, int>	pB = compute_corner(pA, pC, 1);
					std::pair<int, int>	pD = compute_corner(pA, pC, -1);

					if (
						map.find(pA) != map.end() &&
						map.find(pB) != map.end() &&
						map.find(pC) != map.end() &&
						map.find(pD) != map.end()
					)
					{
						if (pA.first == pD.first)
							straight++;
						else
							rotated++;
					}
				}
			}
		}
	}
	std::cout << "grid-like: " << straight << ", total: " << straight + rotated << std::endl;
}

int main(int ac, char **av)
{
	std::set<std::pair<int, int>> map;
	int		map_width;
	int		map_height;
	int				height;
	int				width;
	std::ifstream	file;
	std::string		line;

	if (ac == 1)
		return 1;

	file.open(av[1]);
	if (!file.good())
		return (1);
	height = 0;
	map_width = 0;
	while (!file.eof())
	{
		std::getline(file, line);
		if (line.empty())
			continue ;
		if (!map_width)
			map_width = line.size();
		else if ((std::size_t)map_width != line.size())
			return (1);
		width = 0;
		while (!line.empty())
		{
			if (line.front() == '#')
				map.insert(std::make_pair(height, width));
			line.erase(line.begin());
			width++;
		}
		height++;
	}
	map_height = height;
	file.close();
	count_squares(map, std::make_pair(map_height, map_width));
}

/*
#.###
.##.#
##.##
.#.#.
.##.#

hit    hit   hit   hit   dup   dup   hit
..x..  ..... ..A.. ...A. ...x. ..x.. .....
....x  .x..x ..... ..x.x ..A.C ..... ..x..
.x...  ..... x...x ...C. ...x. A...C A....
...x.  ..... ..... ..... ..... ..... ...C.
.....  .x..x ..C.. ..... ..... ..x.. .x...
*/
