cmake_minimum_required(VERSION 3.10)
project(Lab3_Figures)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${PROJECT_SOURCE_DIR}/include)

add_executable(lab3_main
    main.cpp
    src/Point.cpp
    src/Triangle.cpp
    src/Square.cpp
    src/Octagon.cpp
    src/Array.cpp
)

# GoogleTest optional
find_package(GTest QUIET)
if(GTEST_FOUND)
    enable_testing()
    add_executable(tests
        test/test_figures.cpp
        src/Triangle.cpp
        src/Square.cpp
        src/Octagon.cpp
        src/Point.cpp
    )
    target_link_libraries(tests GTest::GTest GTest::Main)
    add_test(NAME unit_tests COMMAND tests)
endif()
