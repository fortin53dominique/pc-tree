cmake_minimum_required(VERSION 3.12)
project(PQTree VERSION 1.0 LANGUAGES CXX)

# Julia wrapper (CxxWrap) around the PC-tree library.
#
# Configure with the prefix of libcxxwrap-julia, as given by Julia:
#   cmake -S pq_tree -B pq_tree/build \
#         -DCMAKE_PREFIX_PATH="$(julia --project=pq_tree -e 'using CxxWrap; print(CxxWrap.prefix_path())')"
#
# The PC-tree library is built from the parent directory and linked statically
# into libPQTree, so Julia only has to load libPQTree.

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Choose the type of build." FORCE)
endif()

# libcxxwrap-julia (also finds Julia through its bundled FindJulia.cmake)
find_package(JlCxx REQUIRED)
get_target_property(JlCxx_location JlCxx::cxxwrap_julia LOCATION)
get_filename_component(JlCxx_location ${JlCxx_location} DIRECTORY)
message(STATUS "Found JlCxx at ${JlCxx_location}")

# PC-tree library from the parent directory, as a static PIC library
if(NOT TARGET PCTree::PCTree)
    set(PCTREE_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    # UFPC_DEBUG prints every step of makeConsecutive: off for the Julia wrapper,
    # unless configured with -DUSE_OBSERVER=ON
    set(USE_OBSERVER OFF CACHE BOOL "Define UFPC_DEBUG (verbose makeConsecutive)")
    set(_pqtree_shared ${BUILD_SHARED_LIBS})
    set(BUILD_SHARED_LIBS OFF)
    add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/.. pctree EXCLUDE_FROM_ALL)
    set(BUILD_SHARED_LIBS ${_pqtree_shared})
endif()

# The wrapper module loaded from Julia with @wrapmodule
add_library(PQTree SHARED src/pqtree.cxx)
target_include_directories(PQTree PUBLIC include)
target_link_libraries(PQTree PUBLIC PCTree::PCTree JlCxx::cxxwrap_julia)
set_target_properties(PQTree PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION 1
    INSTALL_RPATH "${JlCxx_location}"
    BUILD_RPATH "${JlCxx_location}"
)

# Stand-alone C++ check of the wrapper class (no Julia session needed)
add_executable(tst test/tst_ptr.cxx)
target_link_libraries(tst PRIVATE PQTree)

include(GNUInstallDirs)
install(TARGETS PQTree
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
