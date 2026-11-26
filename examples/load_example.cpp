// Loads "squares.bin" (written by dump_example) and prints it.
#include <array>
#include <iostream>

#include "pickle.h"

int main()
{
    std::array<int, 10> squares;

    usa::Pickle pickle;
    try {
        pickle.load("squares", squares);
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    for (int v : squares)
        std::cout << v << "\n";
    return 0;
}
