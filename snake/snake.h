#pragma once
#pragma once
#include"rule.h"
#include <graphics.h>
#include <windows.h>
enum Diretion
{
	UP,
	DOWN,
	LEFT,
	RIGHT
};
struct Point
{
	int x;
	int y;
};

struct Body
{
	Point point;
	Body* next;
};


class Snake_original
{
public:
	Snake_original();
	~Snake_original();
	bool move(wall& wall, food& food);
	void count_length();
	bool if_eat_food(wall& wall, food& food, const Point& headPos);
	bool if_die(wall& wall);
	void snake_to_wall(wall& wall);
	void get_direction();
	void get_direction_by_keys(int upKey, int downKey, int leftKey, int rightKey);
	void set_direction(Diretion newDirection);
	void reset(Point head, Diretion startDirection, char headSymbol = '@', char bodySymbol = '*');
	Point get_next_head() const;
	Point get_head() const;
	int get_score() const;
	int get_length() const;
protected:
	void release_body();
	Diretion direction;
	int length;
	Body* body;
	int score;
	char head_symbol;
	char body_symbol;
};

class Snake_advanced :public Snake_original
{
	public:
		void snake_change_to_wall(wall& wall);
		bool generate_new_snake(wall& wall);
		
};
class Snake_superior :public Snake_original
{
	public:
		Snake_superior() :Snake_original() { times = 5; }
	int times;//撞墙次数
	void snake_to_food(wall& wall, food& food);
	bool generate_new_snake(wall& wall);
};
