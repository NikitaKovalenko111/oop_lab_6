//
// Created by nikit on 11/1/2026.
//

#ifndef OOP_LAB_4_SIZEOBJECT_H
#define OOP_LAB_4_SIZEOBJECT_H
#include <string>
#include <vector>


class SizeObject {
public:
    SizeObject();
    SizeObject(std::string name, float size);

    std::string getName();
    float getSize();

    void setSize(float size);

    ~SizeObject();
private:
    std::string name;
    float size;
};


#endif //OOP_LAB_4_SIZEOBJECT_H
