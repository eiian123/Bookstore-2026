cmake_minimum_required(VERSION 3.15.2)
project(Bookstore-2026)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Ofast")

include_directories(${PROJECT_SOURCE_DIR}/src/)

#add_executable(code src/FileRestoration.cpp) # Add all *.cpp file after src/main.cpp, like src/Evalvisitor.cpp did

add_executable(code src/main.cpp)

