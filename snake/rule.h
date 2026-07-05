#pragma once

constexpr char NORMAL_FOOD = '$';
constexpr char ANGEL_FOOD = 'A';



class wall
{
public:
	char map[40][40];
	wall();
	wall(int n);
	~wall();

};

class food
{
public:
	int food_count;
	void get_count(wall& wall);
	void generate_food(wall& wall);
	food();
	~food();
};
