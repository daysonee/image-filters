#pragma once
#include "image.hpp"
#include <string>

Image load_image(const std::string& path);

void save_png(const Image& image, const std::string& path);