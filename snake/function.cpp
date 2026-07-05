#include"snake.h"
#include"rule.h"
void refresh_map(Snake_original& snake, wall& wall, food& food)//刷新地图
{
	//清空地图
	for (int i = 1; i < 39; i++)
	{
		for (int j = 1; j < 39; j++)
		{
			if (wall.map[i][j] != '$')
			{
				wall.map[i][j] = ' ';
			}
		}
	}
	snake.snake_to_wall(wall);
	food.get_count(wall);
	if (food.food_count == 0)
	{
		food.generate_food(wall);
	}
}