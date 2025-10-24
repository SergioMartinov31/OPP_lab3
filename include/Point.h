#ifndef POINT_H
#define POINT_H

#include <iostream>
#include <cmath>

class Point {
    friend std::ostream& operator<<(std::ostream& os, const Point& p);
    friend std::istream& operator>>(std::istream& is, Point& p);

public:
    double x{0.0}, y{0.0};
    Point() = default;
    Point(double X, double Y): x(X), y(Y) {}
    double distanceTo(const Point& other) const {
        double dx = x - other.x;
        double dy = y - other.y;
        return std::sqrt(dx*dx + dy*dy);
    }
    ~Point() = default;
};

inline std::ostream& operator<<(std::ostream& os, const Point& p) {
    return os << "(" << p.x << ", " << p.y << ")";
}

inline std::istream& operator>>(std::istream& is, Point& p) {
    return is >> p.x >> p.y;
}

#endif // POINT_H
