#include <fstream>
#include <iostream>
#include <map>
#include <string>

#define PRIORITY "rvbgyo"

void advance_orders(std::string orders)
{
	int				cycles = 0;
	int				remainder = 0;
	std::map<char, int>	value;
	value['r'] = 0;
	value['o'] = 1;
	value['y'] = 2;
	value['g'] = 3;
	value['b'] = 4;
	value['v'] = 5;

	for (std::string::iterator it = orders.begin(); it != orders.end(); it++)
	{
		if (remainder >= value[*it])
			cycles++;
		remainder = value[*it];
	}
	std::cout << "result: " << cycles * 6 + remainder << std::endl;
}

void first(char *file_name)
{
	std::ifstream		file;
	std::string			input;
	char				c;

	file.open(file_name);
	if (!file.good())
		return ;
	while (true)
	{
		file >> c;
		if (file.eof())
			break ;
		input += c;
	}
	advance_orders(input);
}

void second(char *file_name)
{
	std::ifstream		file;
	std::string			input;
	char				c;
	std::map<char, int>	orders;

	file.open(file_name);
	if (!file.good())
		return ;
	while (true)
	{
		file >> c;
		if (file.eof())
			break ;
		orders[c]++;
	}
	for (int i = 0; i < 6; i++)
	{
		while (orders[PRIORITY[i]] > 0)
		{
			input += PRIORITY[i];
			orders[PRIORITY[i]]--;
		}
	}

	advance_orders(input);
}

int main(int ac, char **av)
{

	if (ac == 1)
		return 1;
	first(av[1]);
	second(av[1]);
}
