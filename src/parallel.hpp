#pragma once
#include "image.hpp"
#include "filters.hpp"


void apply_parallel(const Image &src, Image &dst, int worker_count, Filter filter, int radius = 1);

