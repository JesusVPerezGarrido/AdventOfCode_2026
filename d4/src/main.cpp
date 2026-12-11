#include <fstream>
#include <iostream>
#include <vector>
#include <string>

static std::size_t	min_barcode_length(const std::string &s)
{
	std::size_t	length;
	bool		mismatch_flag;
	char		comp_value;

	length = 1;
	std::cerr << "searching length of barcode " << s << std::endl;
	while (length < s.size())
	{
		std::cerr << "--------" << std::endl;
		std::cerr << "checking barcode of size " << length << std::endl;
		mismatch_flag = false;
		for (std::size_t l_iter = 0; !mismatch_flag && l_iter < length; l_iter++)
		{
		std::cerr << "----" << std::endl;
			comp_value = s[l_iter];
			for (std::size_t l_count = 1; !mismatch_flag && l_count * length + l_iter < s.size(); l_count++)
			{
				std::cerr << comp_value << " == " << s[l_count * length + l_iter] << "?" << std::endl;
				if (s[l_count * length + l_iter] == '?')
				{
					std::cerr << "? -> ok" << std::endl;
					continue;
				}
				if (comp_value != s[l_count * length + l_iter])
				{
					if (comp_value == '?')
					{
					std::cerr << "? = " << s[l_count * length + l_iter] << std::endl;
						comp_value = s[l_count * length + l_iter];
					}
					else
					{
						std::cerr << comp_value << " != " << s[l_count * length + l_iter] << "!" << std::endl;
						mismatch_flag = true;
					}
				}
				else
						std::cerr << comp_value << " == " << s[l_count * length + l_iter] << "!" << std::endl;
			}
		}
		if (!mismatch_flag)
		{
			std::cerr << "min: " << length << std::endl;
			return (length);
		}
		length++;
	}
	std::cerr << "size: " << s.size() << std::endl;
	return (s.size());
}

int main(int ac, char **av)
{
	std::ifstream	file;
	std::string		line;
	std::size_t		total;
	
	if (ac == 1)
		return 1;

	file.open(av[1]);
	if (!file.good())
		return (1);
	total = 0;
	while (!file.eof())
	{
		std::getline(file, line);
		if (line.empty())
			continue ;
		total += min_barcode_length(line);
	}
	std::cout << "total: " << total << std::endl;
	file.close();
}
