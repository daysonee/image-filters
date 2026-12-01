#include "filters.hpp"
#include <algorithm>

Pixel invert(const Pixel& p)
{
    return Pixel(255 - p.r, 255 - p.g, 255 - p.b);
}

Image invert_image(const Image &src)
{
    int width = src.get_width();
    int height = src.get_height();
    std::vector<Pixel> pixels;
    for (const Pixel &p : src.get_pixels())
    {
        pixels.push_back(invert(p));
    }
    return Image(width, height, pixels);
}

void invert_rows(const Image &src, Image &dst, int begin_row, int end_row)
{
    for (int y = begin_row; y < end_row; ++y)
    {
        for (int x = 0; x < src.get_width(); ++x)
        {
            int address = y * src.get_width() + x;
            Pixel inverted = invert(src.get_pixel(address));
            dst.change_pixel(inverted, address);
        }
    }
}

Pixel blur_pixel(const Image &src, int x, int y)
{
    int sr = 0, sg = 0, sb = 0;
    for (int dx = -1; dx < 2; ++dx)
    {
        for (int dy = -1; dy < 2; ++dy)
        {
            int cx = std::clamp(x + dx, 0, src.get_width() - 1);
            int cy = std::clamp(y + dy, 0, src.get_height() - 1);
            int address = cy * src.get_width() + cx;
            Pixel p = src.get_pixel(address);
            sr += p.r;
            sg += p.g;
            sb += p.b;
        }
    }
    return Pixel(sr / 9, sg / 9, sb / 9);
}

void blur_rows(const Image &src, Image &dst, int begin_row, int end_row)
{
    for (int y = begin_row; y < end_row; ++y)
    {
        for (int x = 0; x < src.get_width(); ++x)
        {
            int address = y * src.get_width() + x;
            Pixel blured = blur_pixel(src, x, y);
            dst.change_pixel(blured, address);
        }
    }
}
