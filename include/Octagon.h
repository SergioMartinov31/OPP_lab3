#ifndef OCTAGON_H
#define OCTAGON_H

#include "Figure.h"
#include <array>

class Octagon : public Figure {
public:
    Octagon();
    Octagon(const std::array<Point,8>& pts_);
    Octagon(const Octagon& other); //копирование
    Octagon(Octagon&& other) noexcept; //перемещение
    Octagon& operator=(const Octagon& other); // копирующее присваивание
    Octagon& operator=(Octagon&& other) noexcept; //  перемещающее присваивание
    ~Octagon();

    // переопределения Figure
    void print(std::ostream& os) const override;
    void read(std::istream& is) override;
    bool validate() const override;

    Point center() const override;
    double surface() const override;
    operator double() const override;
    bool operator==(const Figure& other) const override;

private:
    Point* pts; //динамический массив из 8 точек
};
#endif // OCTAGON_H
