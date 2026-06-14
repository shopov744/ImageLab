#include "FilterFactory.h"
#include "NegativeFilter.h"
#include "NormalizeFilter.h"
#include "ThresholdFilter.h"
#include "BlurFilter.h"
#include "SharpenFilter.h"
#include "SobelFilter.h"
#include <cstdlib>

Filter* FilterFactory::create(const MyString& name, const MyString& argument) {
    if (name.equals("negative") || name.equals("inversion")) return new NegativeFilter();

    if (name.equals("blur")) return new BlurFilter();

    if (name.equals("sharpen")) return new SharpenFilter();

    if (name.equals("normalize")) return new NormalizeFilter();

    if (name.equals("threshold")) return new ThresholdFilter(argument.empty() ? 128 : std::atoi(argument.c_str()));

    if (name.equals("sobel")) return new SobelFilter(false);

    if (name.equals("sobel-binary")) return new SobelFilter(true, argument.empty() ? 128 : std::atoi(argument.c_str()));

    return nullptr;
}