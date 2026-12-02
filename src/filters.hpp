#pragma once
#include "image.hpp"

enum class Filter
{
    Invert,
    Blur,
    Gray,
    Sobel
};

Pixel invert(const Pixel &pixel);

Image invert_image(const Image &src);

void invert_rows(const Image &src, Image &dst, int begin_row, int end_row);

Pixel blur_pixel(const Image &src, int x, int y, int radius);

void blur_rows(const Image &src, Image &dst, int begin_row, int end_row, int radius);

void apply_rows(const Image &src, Image &dst, int begin_row, int end_row,
                Filter filter, int radius);