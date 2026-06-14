#pragma once
#include "NetpbmImage.h"
#include "Filter.h"
#include "MyVector.hpp"
#include "MyString.h"

class LoadedImage {
    NetpbmImage* image;
    MyString originalPath;
    MyString defaultOutput;
    MyVector<Filter*> filters;
    void clearFilters();
    void copyFrom(const LoadedImage& other);
public:

    LoadedImage();
    LoadedImage(NetpbmImage* image, const MyString& path);
    LoadedImage(const LoadedImage& other);
    LoadedImage& operator=(const LoadedImage& other);
    ~LoadedImage();

    NetpbmImage& getImage();
    const NetpbmImage& getImage() const;
    const MyString& getPath() const;
    void addFilter(Filter* filter);
    void removeFilter(int index);
    void showFilters() const;
    void runFilters();
    bool save(const MyString& outputName) const;
    MyString buildDefaultOutputName() const;
    MyString buildFilterOutputName() const;
};