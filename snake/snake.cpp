#include"snake.h"
#include"rule.h"
namespace
{
	bool is_snake_cell(char cell)
	{
		return cell == '@' || cell == '*' || cell == '&' || cell == '+';
	}
}

Snake_original::Snake_original()
{
	direction = RIGHT;
	length = 3;//初始化蛇的长度
	score = 0;
	head_symbol = '@';
	body_symbol = '*';
	//使用链表来存储蛇的身体
	body = new Body;
	body->point = { 5,3 };
	body->next = new Body;
	body->next->point = { 4,3 };
	body->next->next = new Body;
	body->next->next->point = { 3,3 };
	body->next->next->next = nullptr;


}

Snake_original::~Snake_original()
{
	release_body();
}

void Snake_original::release_body()
{
	Body* current = body;
	while (current != nullptr)
	{
		Body* next = current->next;
		delete current;
		current = next;
	}
	body = nullptr;
}
bool Snake_original::move(wall& wall, food& food)
{
	// 1. 计算新蛇头坐标
	Point new_head = body->point;
	switch (direction)
	{
	case UP:    new_head.y -= 1; break;
	case DOWN:  new_head.y += 1; break;
	case LEFT:  new_head.x -= 1; break;
	case RIGHT: new_head.x += 1; break;
	}

	if (new_head.x <= 0 || new_head.x >= 39 || new_head.y <= 0 || new_head.y >= 39 ||
		wall.map[new_head.y][new_head.x] == '#' || is_snake_cell(wall.map[new_head.y][new_head.x]))
	{
		return false;
	}

	// 2. 判断是否吃到食物（用新蛇头坐标）
	bool ate = if_eat_food(wall, food, new_head);

	// 3. 将新蛇头插入链表
	Body* new_body = new Body;
	new_body->point = new_head;
	new_body->next = body;
	body = new_body;

	// 4. 更新地图上的蛇符号
	//    新头一定画 '@'
	wall.map[new_head.y][new_head.x] = head_symbol;
	//    如果原头部存在（身体长度>1），将原头位置改为身体
	if (body->next != nullptr) {
		Point& oldHead = body->next->point;
		wall.map[oldHead.y][oldHead.x] = body_symbol;
	}

	// 5. 处理尾部
	if (!ate) {
		// 没吃到食物：需要删除尾部
		// 确认身体至少有两节（头+至少一节身体），否则不删除
		if (body->next != nullptr) {
			Body* current = body;
			// 找到倒数第二个节点
			while (current->next->next != nullptr) {
				current = current->next;
			}
			// 记录尾部坐标，用于清空地图对应格子
			Point tail = current->next->point;
			delete current->next;
			current->next = nullptr;
			wall.map[tail.y][tail.x] = ' ';   // 恢复为空地
		}
	}
	// 若吃到食物，则不删尾，蛇身自然+1，地图上食物已被 if_eat_food 清空
	return true;
}



void Snake_original::count_length()
{
	//计算蛇的长度
	int count = 0;
	Body* current = body;
	while (current != nullptr)
	{
		count++;
		current = current->next;
	}
	length = count;
}


bool Snake_original::if_die(wall& wall)
{
	if (body->point.x <= 0 || body->point.x >= 39 || body->point.y <= 0 || body->point.y >= 39 || wall.map[body->point.y][body->point.x] == '#')
	{
		return true;//撞墙死亡
	}
	if (body->next != nullptr)
	{
		Body* current = body->next;
		while (current != nullptr)
		{
			if (body->point.x == current->point.x && body->point.y == current->point.y)
			{
				return true;//撞自己死亡
			}
			current = current->next;
		}
	}
	return false;
}


void Snake_original::snake_to_wall(wall& wall)
{
	wall.map[body->point.y][body->point.x] = head_symbol;//蛇的头部
	//将蛇的身体映射到墙上
	Body* current = body->next;
	while (current != nullptr)
	{
		wall.map[current->point.y][current->point.x] = body_symbol;//蛇的身体
		current = current->next;
	}

}

bool Snake_original::if_eat_food(wall& wall, food& food, const Point& headPos)
{
	const char cell = wall.map[headPos.y][headPos.x];
	if (cell == NORMAL_FOOD || cell == ANGEL_FOOD)
	{
		wall.map[headPos.y][headPos.x] = ' '; // 清空食物符号
		food.food_count--;                    // 减少食物计数
		length++;
		score += (cell == ANGEL_FOOD) ? 20 : 10;
		return true;
	}
	return false;
}



void Snake_original::get_direction()
{
	get_direction_by_keys('W', 'S', 'A', 'D');
}

void Snake_original::get_direction_by_keys(int upKey, int downKey, int leftKey, int rightKey)
{
	// 注意：用 if-else 保证一帧只响应一个方向，避免同时按下两键时方向混乱
	if (GetAsyncKeyState(upKey) & 0x8000) {
		if (direction != DOWN)  direction = UP;
	}
	else if (GetAsyncKeyState(downKey) & 0x8000) {
		if (direction != UP)    direction = DOWN;
	}
	else if (GetAsyncKeyState(leftKey) & 0x8000) {
		if (direction != RIGHT) direction = LEFT;
	}
	else if (GetAsyncKeyState(rightKey) & 0x8000) {
		if (direction != LEFT)  direction = RIGHT;
	}
}

void Snake_original::set_direction(Diretion newDirection)
{
	if ((direction == UP && newDirection == DOWN) ||
		(direction == DOWN && newDirection == UP) ||
		(direction == LEFT && newDirection == RIGHT) ||
		(direction == RIGHT && newDirection == LEFT))
	{
		return;
	}
	direction = newDirection;
}
void Snake_original::reset(Point head, Diretion startDirection, char headSymbol, char bodySymbol)
{
	release_body();
	direction = startDirection;
	length = 3;
	score = 0;
	head_symbol = headSymbol;
	body_symbol = bodySymbol;

	Point body1 = head;
	Point body2 = head;
	switch (startDirection)
	{
	case UP:
		body1.y += 1;
		body2.y += 2;
		break;
	case DOWN:
		body1.y -= 1;
		body2.y -= 2;
		break;
	case LEFT:
		body1.x += 1;
		body2.x += 2;
		break;
	case RIGHT:
		body1.x -= 1;
		body2.x -= 2;
		break;
	}

	body = new Body;
	body->point = head;
	body->next = new Body;
	body->next->point = body1;
	body->next->next = new Body;
	body->next->next->point = body2;
	body->next->next->next = nullptr;
}

Point Snake_original::get_next_head() const
{
	if (body == nullptr)
	{
		return { 0, 0 };
	}
	Point next = body->point;
	switch (direction)
	{
	case UP:    next.y -= 1; break;
	case DOWN:  next.y += 1; break;
	case LEFT:  next.x -= 1; break;
	case RIGHT: next.x += 1; break;
	}
	return next;
}

Point Snake_original::get_head() const
{
	if (body == nullptr)
	{
		return { 0, 0 };
	}
	return body->point;
}

int Snake_original::get_score() const
{
	return score;
}

int Snake_original::get_length() const
{
	return length;
}





void Snake_superior::snake_to_food(wall&wall,food&food)
{
	Body* current = body;
	while (current != nullptr)
	{
		wall.map[current->point.y][current->point.x] = NORMAL_FOOD;//蛇的身体变成食物
		current = current->next;
	}
}//蛇的身体变成食物


bool Snake_superior::generate_new_snake(wall& wall)
{
	Body* current = body;
	while (current != nullptr)
	{
		Body* next = current->next;
		delete current;
		current = next;
	}
	body = nullptr;

	for (int times = 0; times < 1000; times++)
	{
		int dir = rand() % 4;
		int x = rand() % 38 + 1;
		int y = rand() % 38 + 1;

		Point head = { x, y };
		Point body1 = head;
		Point body2 = head;

		switch (dir)
		{
		case 0: // 向上移动，身体在下方
			direction = UP;
			body1.y += 1;
			body2.y += 2;
			break;
		case 1: // 向下移动，身体在上方
			direction = DOWN;
			body1.y -= 1;
			body2.y -= 2;
			break;
		case 2: // 向左移动，身体在右方
			direction = LEFT;
			body1.x += 1;
			body2.x += 2;
			break;
		case 3: // 向右移动，身体在左方
			direction = RIGHT;
			body1.x -= 1;
			body2.x -= 2;
			break;
		}

		if (head.x <= 0 || head.x >= 39 || head.y <= 0 || head.y >= 39 ||
			body1.x <= 0 || body1.x >= 39 || body1.y <= 0 || body1.y >= 39 ||
			body2.x <= 0 || body2.x >= 39 || body2.y <= 0 || body2.y >= 39)
		{
			continue;
		}

		if (wall.map[head.y][head.x] == ' ' &&
			wall.map[body1.y][body1.x] == ' ' &&
			wall.map[body2.y][body2.x] == ' ')
		{
			body = new Body;
			body->point = head;

			body->next = new Body;
			body->next->point = body1;

			body->next->next = new Body;
			body->next->next->point = body2;
			body->next->next->next = nullptr;

			length = 3;

			wall.map[head.y][head.x] = head_symbol;
			wall.map[body1.y][body1.x] = body_symbol;
			wall.map[body2.y][body2.x] = body_symbol;

			return true;
		}
	}

	return false;
}


bool Snake_advanced::generate_new_snake(wall& wall)
{
	Body* current = body;
	while (current != nullptr)
	{
		Body* next = current->next;
		delete current;
		current = next;
	}
	body = nullptr;

	for (int times = 0; times < 1000; times++)
	{
		int dir = rand() % 4;
		int x = rand() % 38 + 1;
		int y = rand() % 38 + 1;

		Point head = { x, y };
		Point body1 = head;
		Point body2 = head;

		switch (dir)
		{
		case 0: // 向上移动，身体在下方
			direction = UP;
			body1.y += 1;
			body2.y += 2;
			break;
		case 1: // 向下移动，身体在上方
			direction = DOWN;
			body1.y -= 1;
			body2.y -= 2;
			break;
		case 2: // 向左移动，身体在右方
			direction = LEFT;
			body1.x += 1;
			body2.x += 2;
			break;
		case 3: // 向右移动，身体在左方
			direction = RIGHT;
			body1.x -= 1;
			body2.x -= 2;
			break;
		}

		if (head.x <= 0 || head.x >= 39 || head.y <= 0 || head.y >= 39 ||
			body1.x <= 0 || body1.x >= 39 || body1.y <= 0 || body1.y >= 39 ||
			body2.x <= 0 || body2.x >= 39 || body2.y <= 0 || body2.y >= 39)
		{
			continue;
		}

		if (wall.map[head.y][head.x] == ' ' &&
			wall.map[body1.y][body1.x] == ' ' &&
			wall.map[body2.y][body2.x] == ' ')
		{
			body = new Body;
			body->point = head;

			body->next = new Body;
			body->next->point = body1;

			body->next->next = new Body;
			body->next->next->point = body2;
			body->next->next->next = nullptr;

			length = 3;

			wall.map[head.y][head.x] = head_symbol;
			wall.map[body1.y][body1.x] = body_symbol;
			wall.map[body2.y][body2.x] = body_symbol;

			return true;
		}
	}

	return false;
}

void Snake_advanced::snake_change_to_wall(wall& wall)
{
	Body* current = body;
	while (current != nullptr)
	{
		wall.map[current->point.y][current->point.x] = '#';//蛇的身体变成墙
		current = current->next;
	}
}//蛇的身体变成墙
