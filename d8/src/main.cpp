#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

struct PasswordConfig
{
	std::string	seed;
	std::size_t	password_start;
	std::size_t	password_length;
};

static std::string	trim(const std::string &value)
{
	std::string::size_type	first;
	std::string::size_type	last;

	first = value.find_first_not_of(" \t\r\n");
	if (first == std::string::npos)
		return ("");
	last = value.find_last_not_of(" \t\r\n");
	return (value.substr(first, last - first + 1));
}

static bool	parse_integer(const std::string &text, std::size_t &value)
{
	std::istringstream	input(text);

	if (!(input >> value))
		return (false);
	input >> std::ws;
	return (input.eof());
}

static bool	parse_config(const char *path, PasswordConfig &config)
{
	std::ifstream	file;
	std::string	line;
	std::string	label;
	std::string	value;
	std::string::size_type	colon;
	bool		has_seed = false;
	bool		has_start = false;
	bool		has_length = false;

	file.open(path);
	if (!file.is_open())
	{
		std::cerr << "Could not open input file: " << path << std::endl;
		return (1);
	}
	while (std::getline(file, line))
	{
		if (trim(line).empty())
			continue ;
		colon = line.find(':');
		if (colon == std::string::npos)
			return (false);
		label = trim(line.substr(0, colon));
		value = trim(line.substr(colon + 1));
		if (label == "Seed" && !has_seed && !value.empty())
		{
			config.seed = value;
			has_seed = true;
		}
		else if (label == "Password start" && !has_start
			&& parse_integer(value, config.password_start)
			&& config.password_start >= 0)
			has_start = true;
		else if (label == "Password length" && !has_length
			&& parse_integer(value, config.password_length)
			&& config.password_length > 0)
			has_length = true;
		else
			return (false);
	}
	return (file.eof() && has_seed && has_start && has_length);
}

static	std::size_t	needed_seed_size(const PasswordConfig &config)
{
	std::size_t	password_length;
	std::size_t	needed_size;
	std::size_t	step;

	needed_size = 1;
	step = 2;
	password_length = config.seed.length() + 1;
	while (password_length < config.password_start + config.password_length)
	{
		password_length += step;
		needed_size += 2;
		step++;
	}
	return (needed_size);
}

static std::string	generate_password(const PasswordConfig &config)
{
	std::size_t seed_size = needed_seed_size(config);
	std::size_t	letter_count = config.seed.length() + 1;
	std::string	seed(config.seed);
	std::string	password("");
	int			step = 1;

	while (letter_count < config.password_start + config.password_length)
	{
		for (int i = step; i > 0 && letter_count < config.password_start + config.password_length; i--)
		{
			letter_count++;
			char	push_char = seed[step + i - 2];
			if (seed.length() < seed_size)
				seed.push_back(push_char);
			else
				password.push_back(push_char);
		}
		if (password.length() > config.password_length)
			password = password.substr(password.length() - config.password_length);
		step++;
	}
	return (password);
}

int main(int ac, char **av)
{
	PasswordConfig	config;
	std::string	password;

	if (ac != 2)
		return (1);
	if (!parse_config(av[1], config))
	{
		std::cerr << "Invalid password configuration in: " << av[1] << std::endl;
		return (1);
	}
	password = generate_password(config);
	std::cout << "Password: " << password << std::endl;
	return (0);
}
