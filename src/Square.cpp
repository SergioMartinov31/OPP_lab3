#include "../include/Square.h"
#include <cmath>
#include <iostream>
#include <typeinfo>

Square::Square() {
    v = new Point[4];
}

Square::Square(const Point& a_, const Point& b_, const Point& c_, const Point& d_) {
    v = new Point[4];
    v[0]=a_; v[1]=b_; v[2]=c_; v[3]=d_;
}


// копирующий конструктор
Square::Square(const Square& other) {
    v = new Point[4];
    for (int i = 0; i < 4; ++i){
         v[i] = other.v[i];
    }
}

// конструктор перемещения
Square::Square(Square&& other) noexcept {
    v = other.v;
    other.v = nullptr;
}

// копирующее присваивание
Square& Square::operator=(const Square& other) {
    if (this == &other) return *this;
    delete[] v;
    v = new Point[4];
    for (int i = 0; i < 4; ++i){
         v[i] = other.v[i];
    }
    return *this;
}

// присваивание перемещением
Square& Square::operator=(Square&& other) noexcept {
    if (this == &other) return *this;
    delete[] v;
    v = other.v;
    other.v = nullptr;
    return *this;
}

Square::~Square() { delete[] v; }

void Square::print(std::ostream& os) const {
    os << "Square: ";
    for (int i = 0; i < 4; ++i){
         os << v[i] << " ";
    }
}

void Square::read(std::istream& is) {
    for (int i = 0; i < 4; ++i){
         is >> v[i];
    }
}

bool Square::validate() const {
    // проверка на равенство сторон (приблизительно) и не нулевые
    auto d = [](const Point& p, const Point& q){
         double dx=p.x-q.x, dy=p.y-q.y; return dx*dx+dy*dy; 
    };
    double s0 = d(v[0],v[1]);
    double s1 = d(v[1],v[2]);
    double s2 = d(v[2],v[3]);
    double s3 = d(v[3],v[0]);
    if (s0 < 1e-12) return false;
    return std::abs(s0-s1) < 1e-6 && std::abs(s1-s2) < 1e-6 && std::abs(s2-s3) < 1e-6;
}

Point Square::center() const {
    return Point((v[0].x + v[2].x)/2.0, (v[0].y + v[2].y)/2.0); //середина диангонали
}

double Square::surface() const {
    double side = v[0].distanceTo(v[1]);
    return side * side;
}

Square::operator double() const { return surface(); }

bool Square::operator==(const Figure& other) const {
    if (typeid(*this) != typeid(other)) return false;
    const Square& o = static_cast<const Square&>(other);
    for (int i=0;i<4;++i) if (v[i].x!=o.v[i].x || v[i].y!=o.v[i].y) return false;
    return true;
}
