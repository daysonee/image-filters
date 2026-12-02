#include "filters.hpp"
#include "image_io.hpp"
#include "parallel.hpp"

#include <exception>
#include <iostream>
#include <string>

struct Options
{
    std::string input_path;
    std::string output_path;
    Filter filter;
    int workers = 0;
    int radius = 5;
};

Options parse_args(int argc, char *argv[])
{
    if (argc < 5)
    {
        throw std::runtime_error("Check syntax. Wrong amount of arguments");
    }
    Options result;
    result.input_path = argv[1];
    result.output_path = argv[2];
    std::string filter = std::string(argv[3]);
    if (filter == "invert")
    {
        result.filter = Filter::Invert;
    }
    else if (filter == "blur")
    {
        result.filter = Filter::Blur;
    }
    else if (filter == "gray")
    {
        result.filter = Filter::Gray;
    }
    else if (filter == "sobel")
    {
        result.filter = Filter::Sobel;
    }
    else
    {
        throw std::runtime_error("Wrong name of filter");
    }
    std::string mode = std::string(argv[4]);
    int i = 5;
    if (mode == "seq")
    {
        result.workers = 0;
    }
    else if (mode == "par")
    {
        if (i >= argc)
        {
            throw std::invalid_argument("Choose amount of threads after par");
        }
        const std::string value = argv[i++];
        std::size_t pos = 0;
        result.workers = std::stoi(value, &pos);

        if (pos != value.size() || result.workers <= 0)
        {
            throw std::invalid_argument("Amount of threads <= 0");
        }
    }
    else
    {
        throw std::invalid_argument("Unknown mode: " + mode + ". Use seq or par");
    }

    if (i < argc)
    {
        if (result.filter != Filter::Blur)
        {
            throw std::invalid_argument("Extra parametrs available only for blur");
        }
        if (argc - i != 2 || std::string(argv[i]) != "--radius")
        {
            throw std::invalid_argument("Expect --radius NUMBER");
        }

        const std::string value = argv[i + 1];
        std::size_t pos = 0;
        result.radius = std::stoi(value, &pos);

        if (pos != value.size() || result.radius < 0 || result.radius > 1450)
        {
            throw std::invalid_argument("Radius should be between 0 and 1450");
        }
    }

    return result;
}

int main(int argc, char *argv[])
{
    try
    {
        Options options = parse_args(argc, argv);

        Image image = load_image(options.input_path);
        Image result = image;
        if (options.workers > 0)
        {
            apply_parallel(image, result, options.workers, options.filter, options.radius);
        }
        else
        {
            apply_rows(image, result, 0, image.get_height(), options.filter, options.radius);
        }
        save_png(result, options.output_path);
    }
    catch (const std::exception &e)
    {
        std::cerr << "ERROR: " << e.what() << '\n';
        return 1;
    }
    return 0;
}