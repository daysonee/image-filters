#include "image_io.hpp"
#include <stdexcept>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

Image load_image(const std::string &path)
{
    int width, height, original_channels;
    stbi_uc *data = stbi_load(path.c_str(), &width, &height, &original_channels, STBI_rgb);
    if (data == nullptr)
    {
        throw std::runtime_error("Cannot load image:" + path);
    }
    std::vector<Pixel> pixels;
    for (std::size_t i = 0; i < (std::size_t)width * height; ++i)
    {
        pixels.push_back(Pixel(data[3 * i], data[3 * i + 1], data[3 * i + 2]));
    }
    stbi_image_free(data);
    return  Image(width, height, pixels);
}

void save_png(const Image& image, const std::string& path){
    std::vector<std::uint8_t> colors;
    std::vector<Pixel> pixels = image.get_pixels();
    for (Pixel p : pixels){
        colors.push_back(p.r);
        colors.push_back(p.g);
        colors.push_back(p.b);
    }
    int result = stbi_write_png(path.c_str(), image.get_width(), image.get_height(), 3, colors.data(), image.get_width() * 3);
    if (result == 0){
        throw std::runtime_error("Cannot write image to " + path);
    }
}