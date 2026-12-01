cmake_minimum_required(VERSION 3.10.0)
project(threads-lab LANGUAGES CXX)

add_executable(image-filters src/main.cpp src/image.cpp src/filters.cpp)
target_compile_features(image-filters PRIVATE cxx_std_17)
