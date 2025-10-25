#include "gtest/gtest.h"
#include "../include/Triangle.h"
#include "../include/Square.h"
#include "../include/Octagon.h"
#include <sstream>
#include <cmath>

TEST(TriangleTest, AreaAndCenter) {
    Triangle t(Point(0,0), Point(4,0), Point(0,3));
    EXPECT_NEAR(t.surface(), 6.0, 1e-6);
    Point c = t.center();
    EXPECT_NEAR(c.x, (0+4+0)/3.0, 1e-6);
    EXPECT_NEAR(c.y, (0+0+3)/3.0, 1e-6);
}

TEST(TriangleTest, Validation) {
    Triangle t1(Point(0,0), Point(1,0), Point(0,1));
    EXPECT_TRUE(t1.validate());
    
    // в линию
    Triangle t2(Point(0,0), Point(1,1), Point(2,2));
    EXPECT_FALSE(t2.validate());

    Triangle t3(Point(0,0), Point(1,0), Point(0.5, 1e-13));
    EXPECT_FALSE(t3.validate());
}

TEST(TriangleTest, Equality) {
    Triangle t1(Point(0,0), Point(1,0), Point(0,1));
    Triangle t2(Point(0,0), Point(1,0), Point(0,1));
    Triangle t3(Point(0,0), Point(2,0), Point(0,1));
    
    EXPECT_TRUE(t1 == t2);
    EXPECT_FALSE(t1 == t3);
}

TEST(TriangleTest, InputOutput) {
    Triangle t1(Point(1,2), Point(3,4), Point(5,6));
    std::stringstream ss;
    t1.print(ss);
    
    Triangle t2;
    std::stringstream ss2("1 2 3 4 5 6");
    t2.read(ss2);
    
    EXPECT_TRUE(t1 == t2);
}

TEST(SquareTest, Area) {
    Square s(Point(0,0), Point(0,2), Point(2,2), Point(2,0));
    EXPECT_NEAR(s.surface(), 4.0, 1e-6);
}

TEST(SquareTest, Validation) {
    Square s1(Point(0,0), Point(0,1), Point(1,1), Point(1,0));
    EXPECT_TRUE(s1.validate());
    
    Square s3(Point(0,0), Point(1,0), Point(1,1), Point(2,1));
    EXPECT_FALSE(s3.validate());
    
}

TEST(SquareTest, Center) {
    Square s(Point(0,0), Point(0,2), Point(2,2), Point(2,0));
    Point c = s.center();
    EXPECT_NEAR(c.x, 1.0, 1e-6);
    EXPECT_NEAR(c.y, 1.0, 1e-6);
}

TEST(SquareTest, DoubleConversion) {
    Square s(Point(0,0), Point(0,2), Point(2,2), Point(2,0));
    double area = static_cast<double>(s);
    EXPECT_NEAR(area, 4.0, 1e-6);
}

TEST(OctagonTest, AreaPositive) {
    std::array<Point,8> pts;
    for (int i=0;i<8;++i) { 
        double ang = i * 2.0 * M_PI / 8.0; 
        pts[i] = Point(cos(ang), sin(ang)); 
    }
    Octagon o(pts);
    EXPECT_GT(o.surface(), 0.0);
    EXPECT_NEAR(o.surface(), 2.0 * sqrt(2), 1e-6); 
}


TEST(OctagonTest, Center) {
    std::array<Point,8> pts;
    for (int i=0;i<8;++i) { 
        double ang = i * 2.0 * M_PI / 8.0; 
        pts[i] = Point(cos(ang), sin(ang)); 
    }
    Octagon o(pts);
    Point c = o.center();
    EXPECT_NEAR(c.x, 0.0, 1e-6);
    EXPECT_NEAR(c.y, 0.0, 1e-6);
}

TEST(OctagonTest, CopyAndMove) {
    std::array<Point,8> pts;
    for (int i=0;i<8;++i) { 
        double ang = i * 2.0 * M_PI / 8.0; 
        pts[i] = Point(cos(ang), sin(ang)); 
    }
    
    Octagon o1(pts);
    Octagon o2(o1);
    EXPECT_TRUE(o1 == o2);
    
    Octagon o3(std::move(o1));
    EXPECT_TRUE(o2 == o3);
    
    Octagon o4;
    o4 = o2;
    EXPECT_TRUE(o2 == o4);

    Octagon o5;
    o5 = std::move(o2);
    EXPECT_TRUE(o3 == o5);
}

TEST(FigureTest, TypeComparison) {
    Triangle t(Point(0,0), Point(1,0), Point(0,1));
    Square s(Point(0,0), Point(0,1), Point(1,1), Point(1,0));

    EXPECT_FALSE(t == s);
}

TEST(PointTest, Distance) {
    Point p1(0,0);
    Point p2(3,4);
    EXPECT_NEAR(p1.distanceTo(p2), 5.0, 1e-6);
}

TEST(PointTest, InputOutput) {
    Point p1(1.5, 2.5);
    std::stringstream ss;
    ss << p1;
    
    Point p2;
    std::stringstream ss2("1.5 2.5");
    ss2 >> p2;
    
    EXPECT_NEAR(p1.x, p2.x, 1e-6);
    EXPECT_NEAR(p1.y, p2.y, 1e-6);
}