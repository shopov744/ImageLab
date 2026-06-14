#include "NegativeFilter.h"

void NegativeFilter::apply(Image& image) const {
    for (int r = 0; r < image.getHeight(); ++r) {
        for (int c = 0; c < image.getWidth(); ++c) {
            Pixel p = image.getPixel(r, c);
            image.setPixel(r, c, Pixel(255 - p.r, 255 - p.g, 255 - p.b));
        }
    }
}

MyString NegativeFilter::getName() const {
    return MyString("negative");
}

Filter* NegativeFilter::clone() const {
    return new NegativeFilter(*this);
}
