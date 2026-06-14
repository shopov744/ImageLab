#pragma once
#include "LoadedImage.h"
#include "MyVector.hpp"

class ImageManager {
    MyVector<LoadedImage*> images;
    int findIndex(const MyString& path) const;

public:
    ~ImageManager();
    bool load(const MyString& path);
    LoadedImage* get(const MyString& path);
    void showAllFilters() const;
    void runAll();
    bool save(const MyString& path, const MyString& output);
};