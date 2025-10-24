#include <iostream>
#include <sstream>
#include <memory>
#include "include/Triangle.h"
#include "include/Square.h"
#include "include/Octagon.h"
#include "include/Array.h"

int main() {
    Array arr;

    // create triangle
    auto t = std::make_unique<Triangle>(Point(0,0), Point(4,0), Point(0,3));
    // create square
    auto s = std::make_unique<Square>(Point(0,0), Point(0,2), Point(2,2), Point(2,0));
    // create octagon (regular unit octagon centered at 0)
    std::array<Point,8> pts;
    for (int i=0;i<8;++i) {
        double ang = i * 2.0 * M_PI / 8.0;
        pts[i] = Point(cos(ang), sin(ang));
    }
    auto o = std::make_unique<Octagon>(pts);

    arr.add(std::move(t));
    arr.add(std::move(s));
    arr.add(std::move(o));

    std::cout << "All figures:\n";
    arr.printSurfaces();
    std::cout << "\nCenters:\n";
    arr.printCenters();
    std::cout << "\nTotal surface = " << arr.totalSurface() << std::endl;

    std::cout << "\nRemoving index 1 (square)...\n";
    arr.remove(1);
    arr.printSurfaces();
    std::cout << "Total surface = " << arr.totalSurface() << std::endl;

    return 0;
}
