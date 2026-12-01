#include <iostream>
#include "filters.hpp"

int main()
{
    Pixel p = Pixel(10, 100, 240);
    std::cout << static_cast<int>(p.r) << " " << static_cast<int>(p.g) << " " << static_cast<int>(p.b) << "\n";
    Pixel p1 = invert(p);
    std::cout << static_cast<int>(p1.r) << " " << static_cast<int>(p1.g) << " " << static_cast<int>(p1.b) << "\n";
}

