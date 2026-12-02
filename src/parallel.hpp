#include "image.hpp"

enum class Filter
{
    Invert,
    Blur
};

void apply_parallel(const Image &src, Image &dst, int worker_count, Filter filter, int radius = 1);

void invert_parallel(const Image &src, Image &dst, int worker_count);