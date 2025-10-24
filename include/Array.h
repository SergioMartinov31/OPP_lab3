#ifndef ARRAY_H
#define ARRAY_H

#include <memory> 
#include <iostream> 
#include <stdexcept> 
#include "Figure.h" 

class Array {
public:
    Array();
    ~Array() = default;

    // no copy
    Array(const Array&) = delete; 
    Array& operator=(const Array&) = delete;

    void add(std::unique_ptr<Figure> fig);
    void remove(size_t index);

    Figure& operator[](size_t index);
    const Figure& operator[](size_t index) const;

    void printSurfaces() const; //вывод площадей
    void printCenters() const; //выод центров
    double totalSurface() const; //общая площадь
    size_t getSize() const;

private:
    std::unique_ptr<std::unique_ptr<Figure>[]> data; // массив указателей на фигуры
    size_t size;
    size_t capacity;
    void resize(); // увеличивает capacity и переносит элементы
};

#endif // ARRAY_H
