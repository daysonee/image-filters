#pragma once
#include "image.hpp"

Pixel invert(const Pixel& pixel);

Image invert_image(const Image& src);

void invert_rows(const Image& src, Image& dst, int begin_row, int end_row);

Pixel blur_pixel(const Image& src, int x, int y, int radius);

void blur_rows(const Image& src, Image& dst, int begin_row, int end_row, int radius);
