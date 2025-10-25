#include "../include/Triangle.h"
#include <cmath>
#include <iostream>
#include <typeinfo> // для typeid

Triangle::Triangle() {
    v = new Point[3];
}

Triangle::Triangle(const Point& a_, const Point& b_, const Point& c_) {
    v = new Point[3];
    v[0] = a_; v[1] = b_; v[2] = c_;
}

Triangle::Triangle(const Triangle& other) { //копирование
    v = new Point[3];
    for (int i=0; i<3; ++i){
         v[i] = other.v[i];
    }
}

Triangle::Triangle(Triangle&& other) noexcept {
    v = other.v;
    other.v = nullptr;
}

Triangle& Triangle::operator=(const Triangle& other) { //Triangle a, b; a = b;
    if (this == &other) return *this;
    delete[] v;
    v = new Point[3];
    for (int i = 0; i < 3; ++i){
         v[i] = other.v[i];
    }
    return *this;
}

Triangle& Triangle::operator=(Triangle&& other) noexcept { // a = Triangle(Point(0,0), Point(1,0), Point(0,1));
    if (this == &other) return *this;
    delete[] v;
    v = other.v;
    other.v = nullptr;
    return *this;
}

Triangle::~Triangle() {
    delete[] v;
}

void Triangle::print(std::ostream& os) const { //вывед: Triangle: (0,0) (1,0) (0,1)
    os << "Triangle: ";
    for (int i = 0; i < 3; ++i){
         os << v[i] << " ";
    }
}

void Triangle::read(std::istream& is) { //читает точки вида:0 0  1 0  0 1
    for (int i = 0; i < 3; ++i){
         is >> v[i];
    }
}

bool Triangle::validate() const {
    return surface() > 1e-12;
}

Point Triangle::center() const {
    return Point((v[0].x + v[1].x + v[2].x)/3.0, (v[0].y + v[1].y + v[2].y)/3.0);
}

double Triangle::surface() const {
    double s = v[0].x*(v[1].y - v[2].y) + v[1].x*(v[2].y - v[0].y) + v[2].x*(v[0].y - v[1].y);
    return std::abs(s)/2.0;
}

Triangle::operator double() const { return surface(); } //приведение к double - площадь

bool Triangle::operator==(const Figure& other) const {
    if (typeid(*this) != typeid(other)) return false;
    const Triangle& o = static_cast<const Triangle&>(other);
    for (int i = 0; i < 3; ++i) if (v[i].x!=o.v[i].x || v[i].y!=o.v[i].y) return false;
    return true;
}
