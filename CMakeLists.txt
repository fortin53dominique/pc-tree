cmake_minimum_required(VERSION 3.12)
project(PCTree VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Default build type when none is given
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    message(STATUS "Setting build type to 'Release' as none was specified.")
    set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Choose the type of build." FORCE)
endif()

# Options
option(USE_OBSERVER "Define UFPC_DEBUG (observer hooks)" ON)
if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
    set(_pctree_top_level ON)
else()
    set(_pctree_top_level OFF)
endif()
option(PCTREE_BUILD_TESTS "Build the bandit test executables" ${_pctree_top_level})

# Library
add_library(${PROJECT_NAME}
    src/PCNode.cpp
    src/PCPolarData.cpp
    src/PCTree_basic.cpp
    src/PCTree_construction.cpp
    src/PCTree_intersect.cpp
    src/PCTree_restriction.cpp
    src/PCTreeForest.cpp
    src/PSTree.cpp
)
add_library(PCTree::PCTree ALIAS ${PROJECT_NAME})

include(GNUInstallDirs)

target_include_directories(${PROJECT_NAME} PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_20)

if(USE_OBSERVER)
    target_compile_definitions(${PROJECT_NAME} PUBLIC UFPC_DEBUG)
    message(STATUS "Observer mode enabled: UFPC_DEBUG is defined.")
endif()

# Position-independent code so the static library can be linked into the Julia wrapper
set_target_properties(${PROJECT_NAME} PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION 1
    POSITION_INDEPENDENT_CODE ON
    WINDOWS_EXPORT_ALL_SYMBOLS ON
)

# Tests (bandit + bigint git submodules: git submodule update --init --recursive)
if(PCTREE_BUILD_TESTS)
    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/libraries/bandit/bandit/bandit.h")
        message(FATAL_ERROR "Test dependencies missing: run 'git submodule update --init --recursive' "
                            "or configure with -DPCTREE_BUILD_TESTS=OFF")
    endif()
    enable_testing()

    add_executable(test_suite test/pctree.cpp test/bandit_main.cpp)
    target_link_libraries(test_suite PRIVATE ${PROJECT_NAME})
    target_include_directories(test_suite PRIVATE libraries/bandit)

    add_executable(test-auto
        test/pctree-auto.cpp
        test/bandit_main.cpp
        libraries/bigint/src/bigint.cpp
    )
    target_link_libraries(test-auto PRIVATE ${PROJECT_NAME})
    target_include_directories(test-auto PRIVATE libraries/bandit libraries/bigint/src)

    add_executable(tst
        test/tst.cxx
        test/bandit_main.cpp
        libraries/bigint/src/bigint.cpp
    )
    target_link_libraries(tst PRIVATE ${PROJECT_NAME})
    target_include_directories(tst PRIVATE libraries/bandit libraries/bigint/src)

    add_executable(test_pstree test/pstree.cpp test/bandit_main.cpp)
    target_link_libraries(test_pstree PRIVATE ${PROJECT_NAME})
    target_include_directories(test_pstree PRIVATE libraries/bandit)
    target_compile_definitions(test_pstree PRIVATE
        PSTREE_TEST_DATA="${CMAKE_CURRENT_SOURCE_DIR}/test/data/pstree_cases.txt")

    add_executable(pstree_bench test/pstree_bench.cpp)
    target_link_libraries(pstree_bench PRIVATE ${PROJECT_NAME})

    add_executable(kalmanson_chord test/kalmanson_chord.cpp)
    target_link_libraries(kalmanson_chord PRIVATE ${PROJECT_NAME})

    add_executable(kalmanson_tree test/kalmanson_tree.cpp)
    target_link_libraries(kalmanson_tree PRIVATE ${PROJECT_NAME})

    add_executable(kalmanson_combined test/kalmanson_combined.cpp)
    target_link_libraries(kalmanson_combined PRIVATE ${PROJECT_NAME})

    add_executable(linear_four_point test/linear_four_point.cpp)
    target_link_libraries(linear_four_point PRIVATE ${PROJECT_NAME})

    add_test(NAME test_suite COMMAND test_suite)
    add_test(NAME test_pstree COMMAND test_pstree)
    add_test(NAME test-auto COMMAND test-auto)
    add_test(NAME tst COMMAND tst)
endif()

# Installation and export
install(TARGETS ${PROJECT_NAME} EXPORT PCTreeTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

# Use from the build tree: find_package(PCTree) with PCTree_DIR=<build dir>
export(EXPORT PCTreeTargets NAMESPACE PCTree:: FILE "${CMAKE_CURRENT_BINARY_DIR}/PCTreeTargets.cmake")
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/PCTreeConfig.cmake"
     "include(\"\${CMAKE_CURRENT_LIST_DIR}/PCTreeTargets.cmake\")\n")

# Use from an install tree
install(EXPORT PCTreeTargets
    NAMESPACE PCTree::
    FILE PCTreeConfig.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/PCTree
)
