#pragma once
#include "Image.h"
#include "MyString.h"

class Filter {
public:
    virtual ~Filter() = default;
    virtual void apply(Image& image) const = 0;
    virtual MyString getName() const = 0;
    virtual Filter* clone() const = 0;
};