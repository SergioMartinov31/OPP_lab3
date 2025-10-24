#ifndef FIGURE_H
#define FIGURE_H

#include <iostream>
#include "Point.h"

class Figure {
    friend std::ostream& operator<<(std::ostream& os, const Figure& f);
    friend std::istream& operator>>(std::istream& is, Figure& f);

protected:
    Figure() = default;

    virtual void print(std::ostream& os) const = 0;
    virtual void read(std::istream& is) = 0;
    virtual bool validate() const = 0;

public:
    virtual ~Figure() = default;

    virtual Point center() const = 0; //центр
    virtual double surface() const = 0; //Площадь

    virtual operator double() const = 0; //перегрузка для: double s = myFigure;
    virtual bool operator==(const Figure& other) const = 0; //перегрузка для =: if (fig1 == fig2) {...}
};


inline std::ostream& operator<<(std::ostream& os, const Figure& fig) {
    fig.print(os);
    return os;
}

inline std::istream& operator>>(std::istream& is, Figure& fig) {
    fig.read(is);
    return is;
}

#endif // FIGURE_H
