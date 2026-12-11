#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

enum	toktype
{
	TT_APPEND,
	TT_MULT,
	TT_DIV,
	TT_REPL,
	TT_BACK,
	TT_OCT
};

struct Button
{
	toktype		type;
	std::string	cond;
	std::string	value;
};

static std::string normalize(const std::string &number)
{
	std::size_t	first;

	first = 0;
	while (first + 1 < number.size() && number[first] == '0')
		first++;
	return number.substr(first);
}

static bool is_digits(const std::string &number)
{
	std::size_t	i;

	if (number.empty())
		return false;
	for (i = 0; i < number.size(); i++)
	{
		if (number[i] < '0' || number[i] > '9')
			return false;
	}
	return true;
}

int str_to_int(const std::string& str)
{
    std::stringstream ss(str);
    int value;

    ss >> value;

    if (ss.fail() || !ss.eof())
        throw std::runtime_error("Invalid integer conversion");

    return value;
}

std::string int_to_string(int value)
{
    std::stringstream ss;

    ss << value;

    return ss.str();
}

static std::string to_octal_digits(const std::string &number)
{
	std::string	decimal;
	std::string	octal;
	std::size_t	i;
	int			remainder;
	int			value;
	bool		started;

	decimal = number;
	while (decimal != "0")
	{
		octal.push_back('0');
		remainder = 0;
		started = false;
		for (i = 0; i < decimal.size(); i++)
		{
			value = remainder * 10 + decimal[i] - '0';
			remainder = value % 8;
			if (value / 8 != 0 || started)
			{
				decimal[i] = static_cast<char>('0' + value / 8);
				started = true;
			}
			else
				decimal[i] = '0';
		}
		octal[octal.size() - 1] = static_cast<char>('0' + remainder);
		decimal = normalize(decimal);
	}
	std::string	result;
	for (i = octal.size(); i > 0; --i)
		result.push_back(octal[i - 1]);
	return result.empty() ? "0" : normalize(result);
}

static bool parse_buttons(const std::string &line, std::vector<Button> &buttons)
{
	std::istringstream	input(line);
	std::string			token;
	std::string			body;
	std::size_t			arrow;
	Button				button;

	while (input >> token)
	{
		if (token.size() < 3 || token[0] != '['
			|| token[token.size() - 1] != ']')
			return false;
		body = token.substr(1, token.size() - 2);
		button.type = TT_BACK;
		button.value = "0";
		button.cond = "0";
		if (body == "oct")
			button.type = TT_OCT;
		else if (body == "bksp")
			button.type = TT_BACK;
		else if (body[0] == '*' || body[0] == '/')
		{
			if (!is_digits(body.substr(1)))
				return false;
			if (body[0] == '*')
				button.type = TT_MULT;
			else
				button.type = TT_DIV;
			button.value = normalize(body.substr(1));
			if (button.type == TT_DIV && button.value == "0")
				return false;
		}
		else if (body.find("->") != std::string::npos)
		{
			arrow = body.find("->");
			if (arrow != 1 || body.size() != 4
				|| body[0] < '0' || body[0] > '9'
				|| body[3] < '0' || body[3] > '9')
				return false;
			button.type = TT_REPL;
			button.cond = body[0];
			button.value = body[3];
		}
		else
		{
			if (!is_digits(body))
				return false;
			button.type = TT_APPEND;
			button.value = normalize(body);
		}
		buttons.push_back(button);
	}
	return !buttons.empty();
}

static std::string press_button(const std::string &number, const Button &button)
{
	std::string	result;
	std::size_t	i;

	switch (button.type)
	{
	case TT_APPEND:
		if (number == "0")
			result = button.value;
		else
			result = number + button.value;
		break;

	case TT_MULT:
		result = int_to_string(str_to_int(number) * str_to_int(button.value));
		break;

	case TT_DIV:
		result = int_to_string(str_to_int(number) / str_to_int(button.value));
		break;

	case TT_REPL:
		result = number;
		for (i = 0; i < result.size(); i++)
			if (result[i] == button.cond[0])
				result[i] = button.value[0];
		break;
	
	case TT_OCT:
		result = to_octal_digits(number);
		break;

	case TT_BACK:
		if (number.size() == 1)
			result = "0";
		else
			result = number.substr(0, number.size() - 1);
		break;
	
	default:
		result = "0";
	}
	if (result.size() > 4)
		result = "0";
	return normalize(result);
}

static int sum_reachable(const std::vector<Button> &buttons)
{
	std::set<std::string>				reachable;
	std::set<std::string>				current;
	std::set<std::string>				next;
	std::set<std::string>::const_iterator	state;
	std::vector<Button>::const_iterator	button;
	int									loop_count;
	int									total;

	reachable.insert("0");
	current.insert("0");
	loop_count = 0;
	while (true)
	{
		if (loop_count++ == 3)
		{
			total = 0;
			for (state = reachable.begin(); state != reachable.end(); state++)
				total += str_to_int(*state);
			std::cerr << "limit 3: " << total << std::endl;
		}
		next.clear();
		for (state = current.begin(); state != current.end(); state++)
		{
			for (button = buttons.begin(); button != buttons.end(); button++)
				next.insert(press_button(*state, *button));
		}
		if (current == next)
			break ;
		reachable.insert(next.begin(), next.end());
		current.swap(next);
	}
	total = 0;
	for (state = reachable.begin(); state != reachable.end(); state++)
		total += str_to_int(*state);
	return total;
}

int main(int ac, char **av)
{
	std::ifstream		file;
	std::string			line;
	int					total;
	std::vector<Button>	buttons;

	if (ac != 2)
		return 1;
	file.open(av[1]);
	if (!file.good())
		return 1;
	while (std::getline(file, line))
	{
		if (line.empty())
			continue ;
		buttons.clear();
		if (!parse_buttons(line, buttons))
		{
			std::cerr << "invalid button list: " << line << std::endl;
			return 1;
		}
	}
	total = sum_reachable(buttons);
	std::cout << "total: " << total << std::endl;
	return 0;
}
