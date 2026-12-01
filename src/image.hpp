#pragma once
#include <cstdint>
#include <vector>

struct Pixel{
    std::uint8_t r;
    std::uint8_t g;
    std::uint8_t b;

    Pixel(std::uint8_t r, std::uint8_t g, std::uint8_t b);
    
};

class Image{
    int width;
    int height;
    std::vector<Pixel> pixels;
    public:
        Image(int width, int height, std::vector<Pixel> pixels);
        int get_width() const;
        int get_height() const;
        const std::vector<Pixel>& get_pixels() const;
        Pixel get_pixel(int address) const;
        void change_pixel(Pixel pixel, int address);
};