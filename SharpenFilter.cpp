#include "SharpenFilter.h"
#include "MyVector.hpp"

static int clamp(int x) {
    return x < 0 ? 0 : (x > 255 ? 255 : x);
}

void SharpenFilter::apply(Image& image) const {

    int kernel[3][3] = {
        {0,-1,0},
        {-1,5,-1},
        {0,-1,0}
    };

    MyVector<Pixel> result;

    for (int r = 0; r < image.getHeight(); r++) {

        for (int c = 0; c < image.getWidth(); c++) {

            int rr = 0;
            int gg = 0;
            int bb = 0;

            for (int kr = -1; kr <= 1; kr++) {

                for (int kc = -1; kc <= 1; kc++) {

                    Pixel p = image.getPixel(r + kr, c + kc);

                    rr += p.r * kernel[kr + 1][kc + 1];
                    gg += p.g * kernel[kr + 1][kc + 1];
                    bb += p.b * kernel[kr + 1][kc + 1];
                }
            }

            result.pushBack(Pixel(
                    clamp(rr),
                    clamp(gg),
                    clamp(bb)
            ));
        }
    }

    int idx = 0;

    for (int r = 0; r < image.getHeight(); r++) {

        for (int c = 0; c < image.getWidth(); c++) {

            image.setPixel(r, c, result[idx++]);
        }
    }
}

MyString SharpenFilter::getName() const {
    return MyString("sharpen");
}

Filter* SharpenFilter::clone() const {
    return new SharpenFilter(*this);
}