#include <cstdint>
#include <vector>
#include "image.hpp"
#include <stdexcept>

    Pixel::Pixel(std::uint8_t r, std::uint8_t g, std::uint8_t b)
    {
        this->r = r;
        this->g = g;
        this->b = b;
    }

    Image::Image(int width, int height, std::vector<Pixel> pixels)
    {
        if (width <= 0 || height <= 0){
            throw std::invalid_argument("Width or height are <= 0");
        }
        const auto expected_size = static_cast<std::size_t>(width) * height;
        if (expected_size != pixels.size()){
            throw std::invalid_argument("Pixel count doesn't equals width * height");
        }
        this->width = width;
        this->height = height;
        this->pixels = pixels;
    }

    int Image::get_width() const
    {
        return width;
    }

    int Image::get_height() const
    {
        return height;
    }

    const std::vector<Pixel>& Image::get_pixels() const
    {
        return pixels;
    }

    Pixel Image::get_pixel(int address) const
    {
        return pixels[address];
    }

    void Image::change_pixel(Pixel pixel, int address){
        pixels[address] = pixel;
    }