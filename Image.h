#pragma once
#include "MyString.h"
#include "Pixel.h"

class Image {
public:
    enum class Format { PBM, PGM, PPM };

    virtual ~Image() = default;
    virtual int getWidth() const = 0;
    virtual int getHeight() const = 0;
    virtual int getMaxValue() const = 0;
    virtual Format getFormat() const = 0;
    virtual void setFormat(Format f) = 0;
    virtual Pixel getPixel(int row, int col) const = 0;
    virtual void setPixel(int row, int col, const Pixel& p) = 0;
    virtual bool save(const MyString& path) const = 0;
};
