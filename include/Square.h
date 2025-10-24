#ifndef SQUARE_H
#define SQUARE_H

#include "Figure.h"

class Square : public Figure {
public:
    Square();
    Square(const Point& a_, const Point& b_, const Point& c_, const Point& d_);
    Square(const Square& other); // копирующий конструктор
    Square(Square&& other) noexcept; // конструктор перемещения
    Square& operator=(const Square& other); // копирующее присваивание
    Square& operator=(Square&& other) noexcept; // присваивание перемещением
    ~Square();

    // переопределения Figure
    void print(std::ostream& os) const override;
    void read(std::istream& is) override;
    bool validate() const override;

    Point center() const override;
    double surface() const override;
    operator double() const override;
    bool operator==(const Figure& other) const override;

private:
    Point* v; // v[0..3]
};
#endif // SQUARE_H
