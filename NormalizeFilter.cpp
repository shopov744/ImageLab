#include "NormalizeFilter.h"

static int clamp(int x) {
    return x < 0 ? 0 : (x > 255 ? 255 : x);
}

void NormalizeFilter::apply(Image& image) const {
    int minV = 255, maxV = 0;
    for (int r = 0; r < image.getHeight(); ++r) {
        for (int c = 0; c < image.getWidth(); ++c) {
            Pixel p = image.getPixel(r, c);
            if (p.r < minV) minV = p.r;
            if (p.g < minV) minV = p.g;
            if (p.b < minV) minV = p.b;
            if (p.r > maxV) maxV = p.r;
            if (p.g > maxV) maxV = p.g;
            if (p.b > maxV) maxV = p.b;
        }
    }

    if (maxV == minV) return;

    for (int r = 0; r < image.getHeight(); ++r) {
        for (int c = 0; c < image.getWidth(); ++c) {
            Pixel p = image.getPixel(r, c);
            image.setPixel(r, c, Pixel(clamp((p.r-minV)*255/(maxV-minV)), clamp((p.g-minV)*255/(maxV-minV)), clamp((p.b-minV)*255/(maxV-minV))));
        }
    }
}
MyString NormalizeFilter::getName() const {
    return MyString("normalize");
}

Filter* NormalizeFilter::clone() const {
    return new NormalizeFilter(*this);
}
