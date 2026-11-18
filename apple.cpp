#include <utility>
#include <random>
#include "apple.h"

apple::apple()
{
}

unsigned apple::get_pos(){
    srand(time(NULL));
    unsigned x = rand() % 10;
    return x;
}

void apple::set_apple_pos(){
    unsigned a_x = get_pos();
    unsigned a_y = get_pos();
    apple_position = {a_x, a_y};
}