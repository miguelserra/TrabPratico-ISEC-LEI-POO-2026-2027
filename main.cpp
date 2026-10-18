#include <iostream>

#include "Ecra.h"

using namespace std;

int main() {


    Ecra ecra;

    ecra.desenhaRectangulo(5,5,20,10);

    cout << ecra.lerBuffer();

    return 0;

}