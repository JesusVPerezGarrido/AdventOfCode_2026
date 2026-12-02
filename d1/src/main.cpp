#include <fstream>
#include <iostream>
#include <map>
#include <cmath>
#include <string>
#include <cstdlib>
#include <cstdlib>
#include <algorithm>

bool ftcmp(const std::map<int,int>::value_type& a, const std::map<int,int>::value_type& b)
{
	return (a.second > b.second);
}

void	pick_three(std::map<int,int> &m, bool max)
{
	std::size_t			result;

	result = 1;
	for (int i = 0; i < 3; i++)
	{
		std::map<int,int>::iterator e;
		if (max)
			e = std::max_element(m.begin(), m.end(), ftcmp);
		else
			e = std::min_element(m.begin(), m.end(), ftcmp);
		result *= e->first;
		m.erase(e);
	}
	std::cout << "result: " << result << std::endl;
}

int main(int ac, char **av)
{
	std::map<int, int>	m;
	std::ifstream		f;
	std::string			s;
	int					n;

	if (ac == 1)
		return 1;
	f.open(av[1]);
	if (!f.good())
		return 1;
	while (!f.eof())
	{
		std::getline(f, s);
		if (s.empty())
			continue;
		n = std::atoi(s.c_str());
		if (m.find(n) != m.end())
			m[n]++;
		else
			m[n] = 1;
	}
	pick_three(m, true);
	pick_three(m, false);
}
