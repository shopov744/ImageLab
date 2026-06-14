#pragma once
#include "Filter.h"
#include "MyString.h"

class FilterFactory {
public:
    static Filter* create(const MyString& name, const MyString& argument = MyString());
};