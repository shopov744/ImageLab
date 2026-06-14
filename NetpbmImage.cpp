#include "NetpbmImage.h"

#include <fstream>
#include <cstring>
#include <algorithm>
#include <cctype>

static bool readNextInt(std::istream& in, int& value) {
    while (true) {
        in >> std::ws;

        if (!in) return false;

        if (in.peek() == '#') {
            char buffer[1024];
            in.getline(buffer, sizeof(buffer));
            continue;
        }

        return static_cast<bool>(in >> value);
    }
}

static int clamp255(int x) {
    return x < 0 ? 0 : (x > 255 ? 255 : x);
}

int NetpbmImage::index(int row, int col) const {
    return row * width + col;
}

NetpbmImage::NetpbmImage() : width(0), height(0), maxValue(255), format(Format::PPM) {}

NetpbmImage::NetpbmImage(int w, int h, int maxV, Format f) : width(w), height(h), maxValue(maxV), format(f) {
    for (int i = 0; i < w * h; ++i) {
        pixels.pushBack(Pixel());
    }
}

int NetpbmImage::getWidth() const {
    return width;
}

int NetpbmImage::getHeight() const {
    return height;
}

int NetpbmImage::getMaxValue() const {
    return maxValue;
}

Image::Format NetpbmImage::getFormat() const {
    return format;
}

void NetpbmImage::setFormat(Format f) {
    format = f;
}

Pixel NetpbmImage::getPixel(int row, int col) const {
    if (row < 0) {
        row = 0;
    }

    if (col < 0) {col = 0;}

    if (row >= height) {row = height - 1;}

    if (col >= width) {col = width - 1;}

    return pixels[index(row, col)];
}

void NetpbmImage::setPixel(int row, int col, const Pixel& p) {

    if (row < 0 || col < 0 || row >= height || col >= width) return;

    pixels[index(row, col)] = Pixel(clamp255(p.r), clamp255(p.g), clamp255(p.b));
}

NetpbmImage* NetpbmImage::load(const MyString& path) {
    std::ifstream in(path.c_str());

    if (!in) return nullptr;

    char magic[3]{};
    in >> magic;
    Format f;

    if (std::strcmp(magic, "P1") == 0) {
        f = Format::PBM;
    }else if (std::strcmp(magic, "P2") == 0) {
        f = Format::PGM;
    }else if (std::strcmp(magic, "P3") == 0) {
        f = Format::PPM;
    }else {
        return nullptr;
    }

    int w = 0, h = 0, maxV = 255;

    if (!readNextInt(in, w) || !readNextInt(in, h)) return nullptr;

    if (f != Format::PBM && !readNextInt(in, maxV)) return nullptr;

    if (w <= 0 || h <= 0 || maxV <= 0) return nullptr;

    NetpbmImage* img = new NetpbmImage(w, h, maxV, f);

    for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
            if (f == Format::PPM) {
                int rr, gg, bb;
                if (!readNextInt(in, rr) || !readNextInt(in, gg) || !readNextInt(in, bb)) {
                    delete img; return nullptr;
                }

                img->setPixel(r, c, Pixel(rr, gg, bb));
            } else {
                int v;
                if (!readNextInt(in, v)) {
                    delete img; return nullptr;
                }

                if (f == Format::PBM) {
                    v = v ? 255 : 0;
                }

                img->setPixel(r, c, Pixel(v));
            }
        }
    }
    return img;
}
bool NetpbmImage::save(const MyString& path) const {
    std::ofstream out(path.c_str());

    if (!out) return false;

    if (format == Format::PBM) {
        out << "P1\n" << width << ' ' << height << "\n";
    }else if (format == Format::PGM) {
        out << "P2\n" << width << ' ' << height << "\n255\n";
    }else {
        out << "P3\n" << width << ' ' << height << "\n255\n";
    }

    for (int r = 0; r < height; ++r) {
        for (int c = 0; c < width; ++c) {
            Pixel p = getPixel(r, c);
            if (format == Format::PPM) {
                out << p.r << ' ' << p.g << ' ' << p.b << ' ';
            }else if (format == Format::PGM) {
                out << ((p.r + p.g + p.b) / 3) << ' ';
            }else {
                out << (((p.r + p.g + p.b) / 3) >= 128 ? 1 : 0) << ' ';
            }
        }
        out << '\n';
    }
    return true;
}
