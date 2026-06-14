#pragma once
#include "Filter.h"

class ThresholdFilter : public Filter {
    int threshold;
public:
    explicit ThresholdFilter(int threshold);
    void apply(Image& image) const override;
    MyString getName() const override;
    Filter* clone() const override;
};