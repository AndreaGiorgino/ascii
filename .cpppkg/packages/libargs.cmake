cmake_minimum_required(VERSION 3.11)

include(FetchContent)

FetchContent_Declare(
libargs
    GIT_REPOSITORY "git@github.com:AndreaGiorgino/libargs"
    GIT_TAG "1.1.0"
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(libargs)
