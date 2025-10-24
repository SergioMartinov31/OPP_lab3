#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "Figure.h"

class Triangle : public Figure {
public:
    Triangle();
    Triangle(const Point& a_, const Point& b_, const Point& c_);
    Triangle(const Triangle& other); //копирование
    Triangle(Triangle&& other) noexcept; //перемещение
    Triangle& operator=(const Triangle& other); //копирующее присваивание
    Triangle& operator=(Triangle&& other) noexcept; //перемещающее присваивание
    ~Triangle();

    // переопределения Figure
    void print(std::ostream& os) const override;
    void read(std::istream& is) override;
    bool validate() const override;

    Point center() const override;
    double surface() const override;
    operator double() const override;
    bool operator==(const Figure& other) const override;

private:
    Point* v; // v[0], v[1], v[2]
};
#endif // TRIANGLE_H
