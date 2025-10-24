#ifndef OCTAGON_H
#define OCTAGON_H

#include "Figure.h"
#include <array>

class Octagon : public Figure {
public:
    Octagon();
    Octagon(const std::array<Point,8>& pts_);
    Octagon(const Octagon& other);
    Octagon(Octagon&& other) noexcept;
    Octagon& operator=(const Octagon& other);
    Octagon& operator=(Octagon&& other) noexcept;
    ~Octagon();

    // Figure overrides
    void print(std::ostream& os) const override;
    void read(std::istream& is) override;
    bool validate() const override;

    Point center() const override;
    double surface() const override;
    operator double() const override;
    bool operator==(const Figure& other) const override;

private:
    Point* pts; // dynamic array of 8 Points
};
#endif // OCTAGON_H
