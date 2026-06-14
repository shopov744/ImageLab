#include "MyString.h"
#include <cstring>

void MyString::copyFrom(const char* str) {
    if (!str) {
        str = "";
    }

    len = std::strlen(str);
    data = new char[len + 1];
    std::strcpy(data, str);
}

MyString::MyString() : data(nullptr), len(0) {
    copyFrom("");
}

MyString::MyString(const char* str) : data(nullptr), len(0) {
    copyFrom(str);
}

MyString::MyString(const MyString& other) : data(nullptr), len(0) {
    copyFrom(other.data);
}

MyString::MyString(MyString&& other) noexcept : data(other.data), len(other.len) {
    other.data = nullptr; other.len = 0;
}

MyString& MyString::operator=(const MyString& other) {
    if (this != &other) {
        delete[] data;
        copyFrom(other.data);
    }

    return *this;
}

MyString& MyString::operator=(MyString&& other) noexcept {
    if (this != &other) {
        delete[] data;
        data = other.data;
        len = other.len;
        other.data = nullptr;
        other.len = 0;
    }

    return *this;
}

MyString::~MyString() {
    delete[] data;
}

const char* MyString::c_str() const {
    return data ? data : "";
}

std::size_t MyString::size() const {
    return len;
}

bool MyString::empty() const {
    return len == 0;
}

void MyString::clear() {
    delete[] data;
    copyFrom("");
}

void MyString::append(const char* str) {
    if (!str) return;

    std::size_t add = std::strlen(str);
    char* nd = new char[len + add + 1];
    std::strcpy(nd, c_str());
    std::strcat(nd, str);
    delete[] data;
    data = nd;
    len += add;
}

void MyString::append(const MyString& other) {
    append(other.c_str());
}

bool MyString::equals(const char* str) const {
    return std::strcmp(c_str(), str ? str : "") == 0;
}

bool MyString::operator==(const MyString& other) const {
    return equals(other.c_str());
}

char& MyString::operator[](std::size_t index) {
    return data[index];
}

const char& MyString::operator[](std::size_t index) const {
    return data[index];
}

std::ostream& operator<<(std::ostream& os, const MyString& str) {
    return os << str.c_str();
}