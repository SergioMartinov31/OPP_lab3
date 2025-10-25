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
    for (int i = 0; i < 8; ++i){
        for (int j = i + 1; j < 8; ++j){
            if (pts[i].x == pts[j].x && pts[i].y == pts[j].y){
                return false;
            }
        } 
    }

    double s01 = (pts[0].x - pts[1].x)*(pts[0].x - pts[1].x) + (pts[0].y - pts[1].y)*(pts[0].y - pts[1].y);
    double s12 = (pts[1].x - pts[2].x)*(pts[1].x - pts[2].x) + (pts[1].y - pts[2].y)*(pts[1].y - pts[2].y);
    double s23 = (pts[2].x - pts[3].x)*(pts[2].x - pts[3].x) + (pts[2].y - pts[3].y)*(pts[2].y - pts[3].y);
    double s34 = (pts[3].x - pts[4].x)*(pts[3].x - pts[4].x) + (pts[3].y - pts[4].y)*(pts[3].y - pts[4].y);
    double s45 = (pts[4].x - pts[5].x)*(pts[4].x - pts[5].x) + (pts[4].y - pts[5].y)*(pts[4].y - pts[5].y);
    double s56 = (pts[5].x - pts[6].x)*(pts[5].x - pts[6].x) + (pts[5].y - pts[6].y)*(pts[5].y - pts[6].y);
    double s67 = (pts[6].x - pts[7].x)*(pts[6].x - pts[7].x) + (pts[6].y - pts[7].y)*(pts[6].y - pts[7].y);
    double s70 = (pts[7].x - pts[0].x)*(pts[7].x - pts[0].x) + (pts[7].y - pts[0].y)*(pts[7].y - pts[0].y);
    
    return std::abs(s01 - s12) < 1e-6 &&
           std::abs(s12 - s23) < 1e-6 &&
           std::abs(s23 - s34) < 1e-6 &&
           std::abs(s34 - s45) < 1e-6 &&
           std::abs(s45 - s56) < 1e-6 &&
           std::abs(s56 - s67) < 1e-6 &&
           std::abs(s67 - s70) < 1e-6;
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
    for (int i = 0; i < 8; ++i){
         if (pts[i].x != o.pts[i].x || pts[i].y != o.pts[i].y){
             return false;
         }
    }
    return true;
}
