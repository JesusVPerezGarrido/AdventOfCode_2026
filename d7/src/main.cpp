#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

struct	Vector2i
{
	Vector2i(int _x, int _y) : x(_x), y(_y) {}
	int	x;
	int	y;
};

class	ALocation
{
	protected:
	public:
		virtual ~ALocation() {}
		virtual Vector2i where() = 0;
		virtual bool can_be_located() = 0;
		virtual ALocation *duplicate() = 0;
};

std::map<std::string, std::set<ALocation *> >	locations;
static bool _can_be_located(const std::string &id);
static Vector2i _where(const std::string &id);
static std::set<std::string>	location_stack;

class	PointLocation : public ALocation
{
	private:
		Vector2i pos;
	public:
		PointLocation(Vector2i _pos) : pos(_pos) {}
		Vector2i	where()
		{
			return (pos);
		}
		bool		can_be_located()
		{
			return (true);
		}
		ALocation	*duplicate()
		{
			return (new PointLocation(pos));
		}
};

class	ModiLocation : public ALocation
{
	private:
		std::string	loc;
		Vector2i	pos;
	public:
		ModiLocation(const std::string &_loc, Vector2i _pos) : loc(_loc), pos(_pos) {}
		Vector2i where()
		{
			Vector2i	loc_vector = _where(loc);
			loc_vector.x += pos.x;
			loc_vector.y += pos.y;
			return (loc_vector);
		}
		bool can_be_located()
		{
			return (_can_be_located(loc));
		}
		ALocation	*duplicate()
		{
			return (new ModiLocation(loc, pos));
		}
};

class	BetwLocation : public ALocation
{
	private:
		std::string	loc1;
		std::string	loc2;
	public:
		BetwLocation(const std::string &_loc1, const std::string &_loc2) : loc1(_loc1), loc2(_loc2) {}
		Vector2i where()
		{
			Vector2i	loc1_vector = _where(loc1);
			Vector2i	loc2_vector = _where(loc2);
			loc1_vector.x = (loc1_vector.x + loc2_vector.x) / 2;
			loc1_vector.y = (loc1_vector.y + loc2_vector.y) / 2;
			return (loc1_vector);
		}
		bool can_be_located()
		{
			return (_can_be_located(loc1) && _can_be_located(loc2));
		}
		ALocation	*duplicate()
		{
			return (new BetwLocation(loc1, loc2));
		}
};

class	MirrLocation : public ALocation
{
	private:
		std::string	loc;
		std::string	refl;
	public:
		MirrLocation(const std::string &_loc, const std::string &_refl) : loc(_loc), refl(_refl) { {}}
		Vector2i where()
		{
			Vector2i	loc_vector = _where(loc);
			Vector2i	refl_vector = _where(refl);
			loc_vector.x = loc_vector.x + (2 *(loc_vector.x - refl_vector.x));
			loc_vector.y = loc_vector.y + (2 *(loc_vector.y - refl_vector.y));
			return (loc_vector);
		}
		bool can_be_located()
		{
			return (_can_be_located(loc) && _can_be_located(refl));
		}
		ALocation	*duplicate()
		{
			return (new MirrLocation(loc, refl));
		}
};

static bool _can_be_located(const std::string &id)
{
	if (location_stack.find(id) != location_stack.end())
		return (false);
	if (locations.find(id) == locations.end())
		return (false);
	location_stack.insert(id);
	for	(std::set<ALocation *>::iterator it = locations[id].begin(); it != locations[id].end(); it++)
	{
		if ((*it)->can_be_located())
		{
			ALocation *copy = (*it)->duplicate();
			location_stack.erase(id);
			locations[id].clear();
			locations[id].insert(copy);
			return (true);
		}
	}
	location_stack.erase(id);
	return (false);
}

static Vector2i _where(const std::string &id)
{
	location_stack.insert(id);
	for	(std::set<ALocation *>::iterator it = locations[id].begin(); it != locations[id].end(); it++)
	{
		if ((*it)->can_be_located())
		{
			Vector2i	pos = (*it)->where();
			if (locations[id].size() > 1)
			{
				locations[id].clear();
				locations[id].insert(new PointLocation(pos));
			}
			location_stack.erase(id);
			return (pos);
		}
	}
	location_stack.erase(id);
	return (Vector2i(0,0));
}

static bool	parse_coordinates(const std::string &text, int &x, int &y)
{
	std::istringstream	input(text);
	char				comma;

	if (!(input >> x >> comma >> y) || comma != ',')
		return (false);
	input >> std::ws;
	return (input.eof());
}

static bool	parse_location(const std::string &line)
{
	std::istringstream	input(line);
	std::string			name;
	std::string			is;
	std::string			type;
	std::string			coordinates;
	int					x;
	int					y;
	ALocation			*location;

	if (!(input >> name >> is >> type) || is != "is")
	{
		return (false);
	}
	if (type == "at")
	{
		if (!(input >> coordinates) || !parse_coordinates(coordinates, x, y))
			return (false);
		input >> std::ws;
		if (!input.eof())
			return (false);
		location = new PointLocation(Vector2i(x, y));
	}
	else if (type == "between")
	{
		std::string	name1;
		std::string	name2;
		std::string	conjunction;

		if (!(input >> name1 >> conjunction >> name2) || conjunction != "and")
			return (false);
		input >> std::ws;
		if (!input.eof())
			return (false);
		location = new MirrLocation(name, name2);
		locations[name1].insert(location);
		location = new MirrLocation(name, name1);
		locations[name2].insert(location);
		location = new BetwLocation(name1, name2);
	}
	else
	{
		std::string	from;
		std::string	reference;

		if (!parse_coordinates(type, x, y) || !(input >> from >> reference) || from != "from")
			return (false);
		input >> std::ws;
		if (!input.eof())
			return (false);
		location = new ModiLocation(name, Vector2i(-x, -y));
		locations[reference].insert(location);
		location = new ModiLocation(reference, Vector2i(x, y));
	}
	locations[name].insert(location);
	return (true);
}

static bool	parse_locations(char *path)
{
	std::ifstream				file(path);
	std::string					line;

	if (!file.good())
		return (false);
	while (!file.eof())
	{
		std::getline(file, line);
		if (line.empty())
			continue ;
		if (!parse_location(line))
			return (false);
	}
	return (true);
}

int main(int ac, char **av)
{

	if (ac != 2)
		return (1);
	if (!parse_locations(av[1]))
		return (1);
	if (locations.find("SHOVEL") != locations.end() && _can_be_located("SHOVEL"))
	{
		Vector2i shovel_coords = _where("SHOVEL");
		std::cout << "shovel location: " << shovel_coords.x << "," << shovel_coords.y << std::endl;
	}
	else
	{
		std::cout << "shovel can't be found" << std::endl;
	}

	if (locations.find("X") != locations.end() && _can_be_located("X"))
	{
		Vector2i barrel_coords = _where("X");
		std::cout << "barrel location: " << barrel_coords.x << "," << barrel_coords.y << std::endl;
	}
	else
	{
		std::cout << "barrel can't be found" << std::endl;
	}
	return (0);
}
