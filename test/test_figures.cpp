#include "gtest/gtest.h"
#include "../include/Triangle.h"
#include "../include/Square.h"
#include "../include/Octagon.h"
#include <sstream>

TEST(TriangleTest, AreaAndCenter) {
    Triangle t(Point(0,0), Point(4,0), Point(0,3));
    EXPECT_NEAR(t.surface(), 6.0, 1e-6);
    Point c = t.center();
    EXPECT_NEAR(c.x, (0+4+0)/3.0, 1e-6);
}

TEST(SquareTest, Area) {
    Square s(Point(0,0), Point(0,2), Point(2,2), Point(2,0));
    EXPECT_NEAR(s.surface(), 4.0, 1e-6);
}

TEST(OctagonTest, AreaPositive) {
    std::array<Point,8> pts;
    for (int i=0;i<8;++i) { double ang = i * 2.0 * M_PI / 8.0; pts[i] = Point(cos(ang), sin(ang)); }
    Octagon o(pts);
    EXPECT_GT(o.surface(), 0.0);
}
