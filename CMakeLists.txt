cmake_minimum_required(VERSION 3.22)
project(peru_client LANGUAGES CXX)

if(NOT ANDROID)
    message(FATAL_ERROR "PERÚ CLIENT es un target Android NDK.")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(
    preloader_android
    GIT_REPOSITORY https://github.com/LiteLDev/preloader-android.git
    GIT_TAG 0.2.2
)
FetchContent_MakeAvailable(preloader_android)

add_library(peru_client SHARED src/PeruClient.cpp)
target_include_directories(peru_client PRIVATE "${preloader_android_SOURCE_DIR}/include")
target_link_libraries(peru_client PRIVATE preloader log)

set_target_properties(peru_client PROPERTIES
    OUTPUT_NAME "peru_client"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/package"
)
