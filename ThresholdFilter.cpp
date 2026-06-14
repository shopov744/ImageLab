#include "ThresholdFilter.h"

static int gray(const Pixel& p) {
    return (p.r + p.g + p.b) / 3;
}

ThresholdFilter::ThresholdFilter(int t) : threshold(t) {}

void ThresholdFilter::apply(Image& image) const {
    for (int r = 0; r < image.getHeight(); ++r) {
        for (int c = 0; c < image.getWidth(); ++c) {
            int v = gray(image.getPixel(r, c)) >= threshold ? 255 : 0;
            image.setPixel(r, c, Pixel(v));
        }
    }
    image.setFormat(Image::Format::PBM);
}
MyString ThresholdFilter::getName() const {
    char b[64];
    std::snprintf(b, sizeof(b), "threshold(%d)", threshold);
    return MyString(b);
}

Filter* ThresholdFilter::clone() const {
    return new ThresholdFilter(*this);
}
