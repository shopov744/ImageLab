#include "SobelFilter.h"
static int clamp(int x) {
    return x < 0 ? 0 : (x > 255 ? 255 : x);
}

static int gray(const Pixel& p) {
    return (p.r + p.g + p.b) / 3;
}

SobelFilter::SobelFilter(bool binary, int t) : binaryMode(binary), threshold(t) {}

void SobelFilter::apply(Image& image) const {
    int gx[3][3] = {{-1,0,1},{-2,0,2},{-1,0,1}};
    int gy[3][3] = {{-1,-2,-1},{0,0,0},{1,2,1}};
    MyVector<Pixel> result;

    for (int r = 0; r < image.getHeight(); ++r) {
        for (int c = 0; c < image.getWidth(); ++c) {
            int sx = 0, sy = 0;
            for (int kr = -1; kr <= 1; ++kr) {
                for (int kc = -1; kc <= 1; ++kc) {
                    int v = gray(image.getPixel(r + kr, c + kc));
                    sx += v * gx[kr + 1][kc + 1];
                    sy += v * gy[kr + 1][kc + 1];
                }
            }

            int mag = clamp((int)std::sqrt((double)sx * sx + (double)sy * sy));
            if (binaryMode) {
                mag = mag >= threshold ? 255 : 0;
            }
            result.pushBack(Pixel(mag));
        }
    }
    int idx = 0;
    for (int r = 0; r < image.getHeight(); ++r) {
        for (int c = 0; c < image.getWidth(); ++c) {
            image.setPixel(r, c, result[idx++]);
        }
    }

    image.setFormat(binaryMode ? Image::Format::PBM : Image::Format::PGM);
}

MyString SobelFilter::getName() const {
    return binaryMode ? MyString("sobel-binary") : MyString("sobel-gray");
}

Filter* SobelFilter::clone() const {
    return new SobelFilter(*this);
}
