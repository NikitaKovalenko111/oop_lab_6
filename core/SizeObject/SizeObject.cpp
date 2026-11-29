//
// Created by nikit on 11/1/2026.
//

#include "SizeObject.h"

SizeObject::SizeObject() {
    this->name = "Размер";
}

std::string SizeObject::getName() {
    return this->name;
}

float SizeObject::getSize() {
    return this->size;
}

void SizeObject::setSize(float size) {
    this->size = size;
}

SizeObject::SizeObject(std::string name, float size): name(name), size(size) {}

SizeObject::~SizeObject() {}
