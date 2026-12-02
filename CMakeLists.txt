cmake_minimum_required(VERSION 3.14.0)
project(threads-lab LANGUAGES CXX)

file(GLOB PROJECT_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
add_executable(image-filters ${PROJECT_SOURCES}
    src/parallel.hpp)
target_include_directories(image-filters PRIVATE third_party/stb)
target_compile_features(image-filters PRIVATE cxx_std_17)

include(FetchContent)

FetchContent_Declare(
    stb
    GIT_REPOSITORY https://github.com/nothings/stb.git
    GIT_TAG f0569113c93ad095470c54bf34a17b36646bbbb5
)

FetchContent_MakeAvailable(stb)
target_include_directories(image-filters PRIVATE "${stb_SOURCE_DIR}")