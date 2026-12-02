#include "filters.hpp"
#include "image_io.hpp"

#include <exception>
#include <iostream>
#include <string>

int main(int argc, char* argv[])
{
    if (argc != 4){
        throw std::runtime_error("Wrong syntax. Example: ./build/image-filters input.jpg output.png blur");
    }

    std::string input_path = argv[1];
    std::string output_path = argv[2];
    std::string filter = argv[3];

    Image image = load_image(input_path);
    Image result = image;
    if (filter == "blur"){
        blur_rows(image, result, 0, image.get_height());
    } else if(filter == "invert"){
        invert_rows(image, result, 0, image.get_height());
    }
    save_png(result, output_path);



}