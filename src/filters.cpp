#include "filters.hpp"
#include <algorithm>

Pixel invert(const Pixel &p)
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

Pixel blur_pixel(const Image &src, int x, int y, int radius)
{
    int sr = 0, sg = 0, sb = 0;
    for (int dx = -abs(radius); dx <= abs(radius); ++dx)
    {
        for (int dy = -abs(radius); dy <= abs(radius); ++dy)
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
    int square = (abs(radius) * 2 + 1) * (abs(radius) * 2 + 1);
    return Pixel(sr / square, sg / square, sb / square);
}

void blur_rows(const Image &src, Image &dst, int begin_row, int end_row, int radius)
{
    for (int y = begin_row; y < end_row; ++y)
    {
        for (int x = 0; x < src.get_width(); ++x)
        {
            int address = y * src.get_width() + x;
            Pixel blured = blur_pixel(src, x, y, radius);
            dst.change_pixel(blured, address);
        }
    }
}

Pixel grayscale(const Pixel &p)
{
    int y = (299 * p.r + 587 * p.g + 114 * p.b) / 1000;
    return Pixel(y, y, y);
}

void grayscale_rows(const Image &src, Image &dst, int begin_row, int end_row)
{
    for (int y = begin_row; y < end_row; ++y)
    {
        for (int x = 0; x < src.get_width(); ++x)
        {
            int address = y * src.get_width() + x;
            Pixel grayscaled = grayscale(src.get_pixel(address));
            dst.change_pixel(grayscaled, address);
        }
    }
}

constexpr int kernel_x[3][3] = {
    {-1, 0, 1},
    {-2, 0, 2},
    {-1, 0, 1}};

constexpr int kernel_y[3][3] = {
    {-1, -2, -1},
    {0, 0, 0},
    {1, 2, 1}};

Pixel sobel_pixel(const Image &src, int x, int y)
{
    int gx = 0, gy = 0;
    for (int dx = -1; dx <= 1; ++dx)
    {
        for (int dy = -1; dy <= 1; ++dy)
        {
            int cx = std::clamp(x + dx, 0, src.get_width() - 1);
            int cy = std::clamp(y + dy, 0, src.get_height() - 1);
            int address = cy * src.get_width() + cx;
            Pixel p = src.get_pixel(address);
            int brightness = grayscale(p).r;
            gx +=  brightness* kernel_x[dy + 1][dx + 1];
            gy += brightness * kernel_y[dy + 1][dx + 1];
        }
    }
    int c = std::min(255, std::abs(gx) + std::abs(gy));
    return Pixel(c, c, c);
}

void sobel_rows(const Image &src, Image &dst, int begin_row, int end_row)
{
    for (int y = begin_row; y < end_row; ++y)
    {
        for (int x = 0; x < src.get_width(); ++x)
        {
            int address = y * src.get_width() + x;
            Pixel sobeled = sobel_pixel(src, x, y);
            dst.change_pixel(sobeled, address);
        }
    }
}

void apply_rows(const Image &src, Image &dst, int begin_row, int end_row,
                Filter filter, int radius)
{
    switch (filter)
    {
    case Filter::Invert:
        invert_rows(src, dst, begin_row, end_row);
        break;

    case Filter::Blur:
        blur_rows(src, dst, begin_row, end_row, radius);
        break;
    case Filter::Gray:
        grayscale_rows(src, dst, begin_row, end_row);
        break;
    case Filter::Sobel:
        sobel_rows(src, dst, begin_row, end_row);
        break;
    default:
        break;
    }
}