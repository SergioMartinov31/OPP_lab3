#include "../include/Octagon.h"
#include <cmath>
#include <iostream>
#include <typeinfo>

Octagon::Octagon() {
    pts = new Point[8];
}

Octagon::Octagon(const std::array<Point,8>& pts_) {
    pts = new Point[8];
    for (int i = 0; i < 8; ++i){
         pts[i] = pts_[i];
    }
}

Octagon::Octagon(const Octagon& other) {
    pts = new Point[8];
    for (int i = 0; i < 8; ++i){
         pts[i] = other.pts[i];
    }
}

Octagon::Octagon(Octagon&& other) noexcept {
    pts = other.pts;
    other.pts = nullptr;
}

Octagon& Octagon::operator=(const Octagon& other) {
    if (this == &other) return *this;
    delete[] pts;
    pts = new Point[8];
    for (int i = 0; i < 8; ++i){
         pts[i] = other.pts[i];
    }
    return *this;
}

Octagon& Octagon::operator=(Octagon&& other) noexcept {
    if (this == &other) return *this;
    delete[] pts;
    pts = other.pts;
    other.pts = nullptr;
    return *this;
}

Octagon::~Octagon() { delete[] pts; }

void Octagon::print(std::ostream& os) const {
    os << "Octagon: ";
    for (int i = 0; i < 8; ++i){
         os << pts[i] << " ";
    }
}

void Octagon::read(std::istream& is) {
    for (int i = 0; i < 8; ++i){
         is >> pts[i];
    }
}

bool Octagon::validate() const {
    // basic: no coincident points

    //проверка на совпадающие точки
    for (int i = 0; i < 8; ++i){
        for (int j=i+1;j<8;++j){
            if (pts[i].x==pts[j].x && pts[i].y==pts[j].y){
                return false;
            }
        } 
    }
    return true;
}

Point Octagon::center() const {
    double sx=0, sy=0;
    for (int i = 0; i < 8; ++i) {
        sx += pts[i].x;
        sy += pts[i].y; 
    }
    return Point(sx/8.0, sy/8.0);
}

double Octagon::surface() const {
    double s = 0.0;
    for (int i = 0; i < 8; ++i) {
        int j = (i + 1) % 8;
        s += pts[i].x * pts[j].y - pts[j].x * pts[i].y;
    }
    return std::abs(s) / 2.0;
}

Octagon::operator double() const { return surface(); }

bool Octagon::operator==(const Figure& other) const {
    if (typeid(*this) != typeid(other)) return false;
    const Octagon& o = static_cast<const Octagon&>(other);
    for (int i=0;i<8;++i){
         if (pts[i].x!=o.pts[i].x || pts[i].y!=o.pts[i].y){
             return false;
         }
    }
    return true;
}
