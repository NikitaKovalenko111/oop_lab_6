//
// Created by nikit on 10/4/2026.
//

#ifndef OOP_LAB_4_POINT_H
#define OOP_LAB_4_POINT_H


class Point {
public:
    Point(float x, float y);
    Point& operator=(const Point& p);

    float getY() const;
    float getX() const;

    void setX(float x);
    void setY(float y);
private:
    float x, y;
};


#endif //OOP_LAB_4_POINT_H
