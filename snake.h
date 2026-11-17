#ifndef SNAKE_H
#define SNAKE_H

#include <utility>

using namespace std;

class Snake
{
public:
    Snake(unsigned x = 0, unsigned y = 0, unsigned mp_size = 10);
    std::pair<unsigned, unsigned> get_position();
    unsigned get_direction();
    

private:
    unsigned now_x, now_y;
    unsigned map_size;
};

#endif