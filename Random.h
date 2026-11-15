//
// Created by pafgoncalves on 22/10/26.
//

#ifndef FICHA4_2_RANDOM_H
#define FICHA4_2_RANDOM_H

#include <random>

class Random {
public:
    Random() = delete;
    static int getRandom(int min, int max);
    static int getRandom(int max);
private:
    static std::mt19937 engine;
};


#endif //FICHA4_2_RANDOM_H
