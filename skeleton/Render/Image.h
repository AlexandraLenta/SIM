#pragma once
#include "Render.h"
#include <map>
#include <string>
#include <vector>

class Image {
public:
    bool load(const char* path);

    // top left
    void draw(float x, float y, float w, float h) const;

    // centered, no stretching, fit the screen
    void drawFit() const;

    void release();

private:
    GLuint tex = 0;
    int imgW = 1, imgH = 1;
};

inline std::map<std::string, Image>& imageCache() {
    static std::map<std::string, Image> cache;
    return cache;
}

inline Image& loadOrGetImage(const std::string& path) {
    auto& cache = imageCache();
    auto it = cache.find(path);
    if (it == cache.end()) {
        it = cache.emplace(path, Image{}).first;
        it->second.load(path.c_str());   // only the first time
    }
    return it->second;
}

static const std::vector<const char*> INTRO_IMAGE_FILES = { "assets/intro1.png", "assets/intro2.png", "assets/intro3.png" };