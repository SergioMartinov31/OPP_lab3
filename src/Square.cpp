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
    // Вычисляем квадраты длин всех сторон
    double dx01 = v[0].x - v[1].x, dy01 = v[0].y - v[1].y;
    double dx12 = v[1].x - v[2].x, dy12 = v[1].y - v[2].y;
    double dx23 = v[2].x - v[3].x, dy23 = v[2].y - v[3].y;
    double dx30 = v[3].x - v[0].x, dy30 = v[3].y - v[0].y;
    
    double s01 = dx01*dx01 + dy01*dy01;
    double s12 = dx12*dx12 + dy12*dy12;
    double s23 = dx23*dx23 + dy23*dy23;
    double s30 = dx30*dx30 + dy30*dy30;
    

    return std::abs(s01 - s12) < 1e-6 &&
           std::abs(s12 - s23) < 1e-6 &&
           std::abs(s23 - s30) < 1e-6;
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
    for (int i = 0; i < 4; ++i) if (v[i].x != o.v[i].x || v[i].y != o.v[i].y){
         return false;
    }
    return true;
}
