#ifndef SRC_HPP
#define SRC_HPP
#include <iostream>
#include <utility>
#include <vector>
#include <cstring>
enum class instruction{UP, DOWN, LEFT, RIGHT, NONE};
//the instruction of the snake

const int MaxWidth = 20;
struct Snake; // forward declare Snake

struct Map{
  // store the necessary information of the map
  bool wall[MaxWidth][MaxWidth];
  bool food[MaxWidth][MaxWidth];
  int width, height;
  int get_height(){
    return height;
  }
  int get_width(){
    return width;
  }
  bool is_food(int x, int y){
    return food[x][y];
  }
  void eat_food(int x, int y){
    food[x][y] = false;
  }
  bool is_wall(int x, int y){
    return wall[x][y];
  }
  
  void initialize(struct Snake *snake);
  void print(struct Snake *snake);

};

struct Snake{
  // store the necessary information of the snake
  std::vector<std::pair<int, int>> body; // head is at index 0
  instruction dir;
  //------------------------------------------
  
  void initialize(int x, int y, instruction ins){
    body.clear();
    body.push_back(std::make_pair(x, y));
    dir = ins;
  }
  int get_length(){
    return body.size();
  }
  bool move(Map* map, instruction ins);
  std::pair<int, std::pair<int,int>*> get_snake(){
    // Return length and pointer to body array
    // We need to use new to create the array as per the hint
    int len = body.size();
    std::pair<int, int>* arr = new std::pair<int, int>[len];
    for(int i = 0; i < len; i++){
      arr[i] = body[i];
    }
    return std::make_pair(len, arr);
  }
};

void Map::initialize(Snake *snake){
  char str[MaxWidth];
  int head_x = -1 , head_y = -1;
  instruction ins;
  
  // Read height and width from stdin
  std::cin >> height >> width;
  
  // Initialize arrays
  memset(wall, 0, sizeof(wall));
  memset(food, 0, sizeof(food));
  
  // Read map
  for(int i = 0; i < height; i++){
    std::cin >> str;
    for(int j = 0; j < width; j++){
      if(str[j] == '#'){
        wall[i][j] = true;
      } else if(str[j] == '*'){
        food[i][j] = true;
      } else if(str[j] == '@'){
        head_x = i;
        head_y = j;
      }
    }
  }
  
  // Read initial direction
  char dir_char;
  std::cin >> dir_char;
  switch(dir_char){
    case 'U':
      ins = instruction::UP;
      break;
    case 'D':
      ins = instruction::DOWN;
      break;
    case 'L':
      ins = instruction::LEFT;
      break;
    case 'R':
      ins = instruction::RIGHT;
      break;
    default:
      ins = instruction::NONE;
  }
  
  snake->initialize(head_x, head_y, ins);
}

bool Snake::move(Map* map, instruction ins){
  // Check if opposite direction
  if(ins != instruction::NONE){
    if((dir == instruction::UP && ins == instruction::DOWN) ||
       (dir == instruction::DOWN && ins == instruction::UP) ||
       (dir == instruction::LEFT && ins == instruction::RIGHT) ||
       (dir == instruction::RIGHT && ins == instruction::LEFT)){
      return false; // death by opposite direction
    }
    dir = ins;
  }
  
  // Calculate new head position
  int head_x = body[0].first;
  int head_y = body[0].second;
  int new_x = head_x, new_y = head_y;
  
  switch(dir){
    case instruction::UP:
      new_x--;
      break;
    case instruction::DOWN:
      new_x++;
      break;
    case instruction::LEFT:
      new_y--;
      break;
    case instruction::RIGHT:
      new_y++;
      break;
    default:
      break;
  }
  
  // Check bounds
  if(new_x < 0 || new_x >= map->get_height() || new_y < 0 || new_y >= map->get_width()){
    return false;
  }
  
  // Check wall
  if(map->is_wall(new_x, new_y)){
    return false;
  }
  
  // Check self-collision (check against all body parts except tail if not eating)
  bool eating = map->is_food(new_x, new_y);
  if(!eating){
    // If not eating, tail will be removed, so check against all but last
    for(size_t i = 0; i < body.size() - 1; i++){
      if(body[i].first == new_x && body[i].second == new_y){
        return false;
      }
    }
  } else {
    // If eating, check against all body parts
    for(size_t i = 0; i < body.size(); i++){
      if(body[i].first == new_x && body[i].second == new_y){
        return false;
      }
    }
  }
  
  // Move: insert new head
  body.insert(body.begin(), std::make_pair(new_x, new_y));
  
  // If not eating, remove tail
  if(!eating){
    body.pop_back();
  } else {
    // Eat the food
    map->eat_food(new_x, new_y);
  }
  
  return true;
}

void Map::print(Snake *snake){
  auto snake_body = snake->get_snake();
  int len = snake_body.first;
  std::pair<int,int>* arr = snake_body.second;
  
  // Create a grid
  char grid[MaxWidth][MaxWidth];
  for(int i = 0; i < height; i++){
    for(int j = 0; j < width; j++){
      if(wall[i][j]){
        grid[i][j] = '#';
      } else if(food[i][j]){
        grid[i][j] = '*';
      } else {
        grid[i][j] = '.';
      }
    }
  }
  
  // Place snake body (from tail to head, so head overwrites)
  for(int i = 0; i < len; i++){
    grid[arr[i].first][arr[i].second] = 'o';
  }
  // Place head
  if(len > 0){
    grid[arr[0].first][arr[0].second] = '@';
  }
  
  // Output
  for(int i = 0; i < height; i++){
    for(int j = 0; j < width; j++){
      std::cout << grid[i][j];
    }
    std::cout << std::endl;
  }
  
  // Free allocated memory
  delete[] arr;
}

struct Game{
  Map *map;
  Snake *snake;
  int score;
  int round;
  void initialize(){
    map = new Map();
    snake = new Snake();
    map->initialize(snake);
    score = 0;
    round = 0;
  }
  bool step()
  {
    char str[MaxWidth];
    std::cin >> str;
    instruction ins;
    switch(str[0]){
      case 'U':
        ins = instruction::UP;
        break;
      case 'D':
        ins = instruction::DOWN;
        break;
      case 'L':
        ins = instruction::LEFT;
        break;
      case 'R':
        ins = instruction::RIGHT;
        break;
      default:
        ins = instruction::NONE;
    }
    if(snake->move(map, ins)){
      score++;
    }else{
      return false;
    }
    return true;
  }
  void print(){
    std::cout<< "Round: " << round << std::endl;
    map->print(snake);
  }
  void play()
  {
    while(step()){
      round++;
      print();
    }
    score += snake->get_length() ;
    std::cout << "Game Over" << std::endl;
    std::cout << "Score: " << score << std::endl;
  }
};
#endif
