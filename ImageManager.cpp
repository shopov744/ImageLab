#include "ImageManager.h"

ImageManager::~ImageManager() {
    for (std::size_t i = 0; i < images.size(); ++i) delete images[i];
}

int ImageManager::findIndex(const MyString& path) const {
    for (std::size_t i = 0; i < images.size(); ++i) if (images[i]->getPath() == path) return (int)i;

    return -1;
}

bool ImageManager::load(const MyString& path) {
    if (findIndex(path) != -1) {
        std::cout << "Image already loaded: " << path << "\n"; return true;
    }

    NetpbmImage* img = NetpbmImage::load(path);

    if (!img) return false;

    images.pushBack(new LoadedImage(img, path));

    return true;
}

LoadedImage* ImageManager::get(const MyString& path) {
    int idx = findIndex(path);

    return idx == -1 ? nullptr : images[idx];
}
void ImageManager::showAllFilters() const {
    if (images.empty()) {
        std::cout << "No loaded images.\n"; return;
    }

    for (std::size_t i = 0; i < images.size(); ++i) {
        std::cout << "Image: " << images[i]->getPath() << "\n";
        images[i]->showFilters();
    }
}
void ImageManager::runAll() {
    for (std::size_t i = 0; i < images.size(); ++i) {
        images[i]->runFilters();
        bool ok = images[i]->save(MyString());
        std::cout << (ok ? "Saved result for " : "Save failed for ") << images[i]->getPath() << "\n";
    }
}
bool ImageManager::save(const MyString& path, const MyString& output) {
    LoadedImage* img = get(path);

    if (!img) return false;

    img->runFilters();
    return img->save(output);
}