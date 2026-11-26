// Saves an array of squares to "squares.bin".
#include <array>
#include <iostream>

#include "pickle.h"

int main()
{
    std::array<int, 10> squares;
    for (int i = 0; i < 10; i++)
        squares[i] = i * i;

    usa::Pickle pickle;
    pickle.dump("squares", squares); // writes squares.bin

    std::cout << "Saved " << squares.size() << " values to squares.bin\n";
    return 0;
}
