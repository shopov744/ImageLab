#include "LoadedImage.h"

#include <iostream>
#include <cstring>

LoadedImage::LoadedImage() : image(nullptr) {}

LoadedImage::LoadedImage(NetpbmImage* img, const MyString& path) : image(img), originalPath(path) {
    defaultOutput = buildDefaultOutputName();
}

void LoadedImage::clearFilters() {
    for (std::size_t i = 0; i < filters.size(); ++i) delete filters[i]; filters.clear();
}

void LoadedImage::copyFrom(const LoadedImage& other) {
    image = new NetpbmImage(other.getImage());

    originalPath = other.originalPath;
    defaultOutput = other.defaultOutput;

    for (std::size_t i = 0; i < other.filters.size(); ++i) {
        filters.pushBack(other.filters[i]->clone());
    }

}

LoadedImage::LoadedImage(const LoadedImage& other) : image(nullptr) {
    copyFrom(other);
}

LoadedImage& LoadedImage::operator=(const LoadedImage& other) {
    if (this != &other) {
        delete image; clearFilters(); copyFrom(other);
    }
    return *this;
}

LoadedImage::~LoadedImage() {
    delete image; clearFilters();
}

NetpbmImage& LoadedImage::getImage() {
    return *image;
}

const NetpbmImage& LoadedImage::getImage() const {
    return *image;
}

const MyString& LoadedImage::getPath() const {
    return originalPath;
}

void LoadedImage::addFilter(Filter* filter) {
    filters.pushBack(filter);
}

void LoadedImage::removeFilter(int index) {
    if (index < 0 || (std::size_t)index >= filters.size()) throw std::out_of_range("Invalid filter index");

    delete filters[index]; filters.removeAt(index);
}

void LoadedImage::showFilters() const {
    if (filters.empty()) {
        std::cout << "No filters for " << originalPath << "\n"; return;
    }

    for (std::size_t i = 0; i < filters.size(); ++i) {
        std::cout << i << ": " << filters[i]->getName() << "\n";
    }
}

void LoadedImage::runFilters() {
    for (std::size_t i = 0; i < filters.size(); ++i) {
        filters[i]->apply(*image);
    }
}

bool LoadedImage::save(const MyString& outputName) const {
    return image->save(outputName.empty() ? defaultOutput : outputName);
}

MyString LoadedImage::buildDefaultOutputName() const {
    MyString res(originalPath);
    const char* dot = std::strrchr(res.c_str(), '.');
    MyString out;

    if (dot) {
        std::size_t prefix = dot - res.c_str();
        char* tmp = new char[prefix + 1];
        std::strncpy(tmp, res.c_str(), prefix);
        tmp[prefix] = '\0';
        out = MyString(tmp);
        delete[] tmp;
        out.append("_processed");
        out.append(dot);
    } else {
        out = res; out.append("_processed.ppm");
    }

    return out;
}

MyString LoadedImage::buildFilterOutputName() const {
    const char* p = originalPath.c_str();

    int lastSlash = -1;
    int lastDot = -1;

    for (int i = 0; p[i] != '\0'; i++) {
        if (p[i] == '/' || p[i] == '\\') {
            lastSlash = i;
        }

        if (p[i] == '.') {
            lastDot = i;
        }
    }

    int start = lastSlash + 1;
    int end = lastDot == -1 ? (int)originalPath.size() : lastDot;

    char* baseName = new char[end - start + 1];

    int index = 0;

    for (int i = start; i < end; i++) {
        baseName[index++] = p[i];
    }

    baseName[index] = '\0';

    MyString result(baseName);
    delete[] baseName;

    for (std::size_t i = 0; i < filters.size(); i++) {
        result.append("_");
        result.append(filters[i]->getName());
    }

    if (image->getFormat() == Image::Format::PBM) {
        result.append(".pbm");
    }else if (image->getFormat() == Image::Format::PGM) {
        result.append(".pgm");
    }else {
        result.append(".ppm");
    }

    return result;
}
