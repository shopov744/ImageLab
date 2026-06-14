#include "BlurFilter.h"
#include <algorithm>
#include "MyVector.hpp"

static int clamp(int x) {
    return x < 0 ? 0 : (x > 255 ? 255 : x);
}

void BlurFilter::apply(Image& image) const {

    int kernel[3][3] = {
        {1,1,1},
        {1,1,1},
        {1,1,1}
    };

    MyVector<Pixel> result;

    for (int r = 0; r < image.getHeight(); r++) {

        for (int c = 0; c < image.getWidth(); c++) {

            int rr = 0;
            int gg = 0;
            int bb = 0;

            for (int kr = -1; kr <= 1; kr++) {

                for (int kc = -1; kc <= 1; kc++) {

                    int pixelRow = r + kr;
                    int pixelCol = c + kc;

                    if (pixelRow < 0) pixelRow = 0;
                    if (pixelCol < 0) pixelCol = 0;

                    if (pixelRow >= image.getHeight()) {
                        pixelRow = image.getHeight() - 1;
                    }

                    if (pixelCol >= image.getWidth()) {
                        pixelCol = image.getWidth() - 1;
                    }

                    Pixel p = image.getPixel(pixelRow, pixelCol);

                    rr += p.r * kernel[kr + 1][kc + 1];
                    gg += p.g * kernel[kr + 1][kc + 1];
                    bb += p.b * kernel[kr + 1][kc + 1];
                }
            }

            rr /= 9;
            gg /= 9;
            bb /= 9;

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

MyString BlurFilter::getName() const {
    return MyString("blur");
}

Filter* BlurFilter::clone() const {
    return new BlurFilter(*this);
}