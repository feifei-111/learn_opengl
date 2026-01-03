cmake_minimum_required(VERSION 3.28.0)
project(fg_test)

if (NOT DEFINED CHAP)
    message(FATAL_ERROR "Must specifie target CHAP, for example `-DCHAP=chap1`")
endif()

add_executable(main src/main.cc src/${CHAP}/render.cc)
find_package(fg REQUIRED)
target_link_libraries(
    main PRIVATE
    fg::fg
)
target_include_directories(
    main PRIVATE
    src/${CHAP}/
)
