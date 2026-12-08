#pragma once

#include "plugInData.hpp"

class Vector2 {
private:
    Vector2Data vec;
public:
    Vector2(int x = 0, int y = 0) : vec{x, y} {}
    int getX() const { return vec.x; }
    int getY() const { return vec.y; }
    void setX(int x) { vec.x = x; }
    void setY(int y) { vec.y = y; }
    Vector2Data* getData() { return &vec; }
    const Vector2Data* getData() const { return &vec; }
    Vector2 operator+(const Vector2Data& other) const { return Vector2(vec.x + other.x, vec.y + other.y); }
    Vector2 operator-(const Vector2Data& other) const { return Vector2(vec.x - other.x, vec.y - other.y); }
    Vector2 operator*(int scalar) const { return Vector2(vec.x * scalar, vec.y * scalar); }
    Vector2 operator/(int scalar) const { return Vector2(vec.x / scalar, vec.y / scalar); }
    Vector2& operator+=(const Vector2Data& other) { vec.x += other.x; vec.y += other.y; return *this; }
    Vector2& operator-=(const Vector2Data& other) { vec.x -= other.x; vec.y -= other.y; return *this; }
    Vector2& operator=(const Vector2Data& other) { vec.x = other.x; vec.y = other.y; return *this; }
    bool operator==(const Vector2Data& other) const { return vec.x == other.x && vec.y == other.y; }
    bool operator!=(const Vector2Data& other) const { return !this->operator==(other); }
    bool operator<(const Vector2Data& other) const { return vec.x < other.x && vec.y < other.y; }
    bool operator>(const Vector2Data& other) const { return vec.x > other.x && vec.y > other.y; }
    bool operator<=(const Vector2Data& other) const { return vec.x <= other.x && vec.y <= other.y; }
    bool operator>=(const Vector2Data& other) const { return vec.x >= other.x && vec.y >= other.y; }
};
