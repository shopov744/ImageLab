#pragma once
#include "Filter.h"
#include "MyVector.hpp"

class SobelFilter : public Filter {
    bool binaryMode;
    int threshold;
public:
    SobelFilter(bool binaryMode = false, int threshold = 128);
    void apply(Image& image) const override;
    MyString getName() const override;
    Filter* clone() const override;
};