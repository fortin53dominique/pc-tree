cmake_minimum_required(VERSION 3.8)
project(PCTreeExample CXX)
set(CMAKE_CXX_STANDARD 17)

set(PCTree_DIR "$ENV{PCTree_LIB_DIRS}")
find_package(PCTree REQUIRED)
find_library(pctree libPCTree.so PATHS ${PCTree_DIR})

set(PCTree_INCLUDE_DIRS "$ENV{PCTree_INCLUDE_DIRS}")

add_executable(example pctree.cpp)
target_include_directories(example PRIVATE ${PCTree_INCLUDE_DIRS})
target_link_libraries(example ${pctree})
