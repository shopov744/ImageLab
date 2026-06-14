cmake_minimum_required(VERSION 4.0)
project(_original)

set(CMAKE_CXX_STANDARD 20)

add_executable(_original main.cpp
        MyString.cpp
        MyString.h
        Pixel.cpp
        Pixel.h
        Image.h
        Filter.h
        BlurFilter.cpp
        BlurFilter.h
        SharpenFilter.cpp
        SharpenFilter.h
        SobelFilter.cpp
        SobelFilter.h
        NegativeFilter.cpp
        NegativeFilter.h
        ThresholdFilter.cpp
        ThresholdFilter.h
        NormalizeFilter.cpp
        NormalizeFilter.h
        LoadedImage.cpp
        LoadedImage.h
        ImageManager.cpp
        ImageManager.h
        FilterFactory.cpp
        FilterFactory.h
        Aplication.cpp
        Aplication.h
        MyVector.hpp
        NetpbmImage.cpp
        NetpbmImage.h
)
