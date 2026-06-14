#pragma once
#include "Image.h"
#include "MyVector.hpp"

class NetpbmImage : public Image {
    int width;
    int height;
    int maxValue;
    Format format;
    MyVector<Pixel> pixels;
    int index(int row, int col) const;
public:
    NetpbmImage();
    NetpbmImage(int width, int height, int maxValue, Format format);
    int getWidth() const override;
    int getHeight() const override;
    int getMaxValue() const override;
    Format getFormat() const override;
    void setFormat(Format f) override;
    Pixel getPixel(int row, int col) const override;
    void setPixel(int row, int col, const Pixel& p) override;
    bool save(const MyString& path) const override;
    static NetpbmImage* load(const MyString& path);
};