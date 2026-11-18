#ifndef APPLE_H
#define APPLE_H

#include <utility>

class apple
{
public:
    apple();
    void set_apple_pos();
    unsigned get_pos();


private:
    std::pair<unsigned, unsigned> apple_position;
};

#endif