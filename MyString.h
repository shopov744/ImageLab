#pragma once
#include <cstddef>
#include <iostream>

class MyString {
    char* data;
    std::size_t len;
    void copyFrom(const char* str);
public:
    MyString();
    MyString(const char* str);
    MyString(const MyString& other);
    MyString(MyString&& other) noexcept;
    MyString& operator=(const MyString& other);
    MyString& operator=(MyString&& other) noexcept;
    ~MyString();

    const char* c_str() const;
    std::size_t size() const;
    bool empty() const;
    void clear();
    void append(const char* str);
    void append(const MyString& other);
    bool equals(const char* str) const;
    bool operator==(const MyString& other) const;
    char& operator[](std::size_t index);
    const char& operator[](std::size_t index) const;
};
std::ostream& operator<<(std::ostream& os, const MyString& str);