#pragma once
#include "Filter.h"

class NormalizeFilter : public Filter {
public:
    void apply(Image& image) const override;
    MyString getName() const override;
    Filter* clone() const override;
};