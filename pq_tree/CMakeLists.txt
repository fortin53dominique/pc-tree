cmake_minimum_required(VERSION 3.8)
project(PQTree VERSION 1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_BUILD_TYPE $ENV{CMAKE_BUILD_TYPE})
set(BUILD_SHARED_LIBS "ON")

unset(Julia_EXECUTABLE CACHE)
set(Julia_PREFIX "$ENV{JULIA}")
list(APPEND CMAKE_PREFIX_PATH ${Julia_PREFIX})
message(STATUS "=> ${CMAKE_PREFIX_PATH}")
set(CXXWRAP_PREFIX "${Julia_PREFIX}/libcxxwrap-julia")

set(Julia_INCLUDE_DIRS "${Julia_PREFIX}/include/julia")
set(Julia_LIB_DIRS "${Julia_PREFIX}/lib")
set(CXXWRAP_INCLUDE_DIRS "${CXXWRAP_PREFIX}/include")
set(CXXWRAP_LIB_DIRS "${CXXWRAP_PREFIX}/lib")

set(PCTree_PREFIX "$ENV{PCTree}")
set(PCTree_INCLUDE_DIRS "${PCTree_PREFIX}/include")
set(PCTree_LIB_DIRS "${PCTree_PREFIX}/build-debug")

list(APPEND CMAKE_MODULE_PATH ${Julia_PREFIX} ${CXXWRAP_PREFIX} ${PCTree_PREFIX})
message(STATUS "=> ${CMAKE_MODULE_PATH}")
find_package(Julia REQUIRED MODULE)
message(STATUS "${Julia_DIR}")

set(PCTree_DIR "${PCTree_PREFIX}")
find_package(PCTree REQUIRED CONFIG)
message(STATUS "${PCTree_DIR}")

message("${CXXWRAP_INCLUDE_DIRS}")
message("${CXXWRAP_LIB_DIRS}")
message("${PCTree_INCLUDE_DIRS}")
message("${PCTree_LIB_DIRS}")

find_library(pctree libPCTree.so PATHS ${PCTree_LIB_DIRS})
find_library(julia libjulia.so PATHS ${Julia_LIB_DIRS})
find_library(cxxwrap_julia libcxxwrap_julia.so PATHS ${CXXWRAP_LIB_DIRS})
message("pctree => ${pctree} ")
message("julia => ${julia} ")
message("cxxwrap_julia => ${cxxwrap_julia} ")

set(SOURCE_FILES
    src/pqtree.cxx
)
list(APPEND includedirs 
	    ${PCTree_INCLUDE_DIRS}
	    ${Julia_INCLUDE_DIRS}
	    ${CXXWRAP_INCLUDE_DIRS}
)

set(CMAKE_POSITION_INDEPENDENT_CODE "ON") #for -fPIC in objlib
add_library(objlib OBJECT ${SOURCE_FILES})
target_include_directories(objlib PUBLIC "include" ${includedirs})

message("objlib $<TARGET_OBJECTS:objlib>")
add_executable(tst $<TARGET_OBJECTS:objlib> test/tst.cxx)
target_include_directories(tst PUBLIC "include" ${includedirs})
target_link_libraries(tst PRIVATE ${pctree} ${julia} ${cxxwrap_julia})


#relocation problem with objlib
add_library(${PROJECT_NAME} SHARED $<TARGET_OBJECTS:objlib>)

#target_include_directories(${PROJECT_NAME} PUBLIC ${includedirs})

set(pqtree "lib${PROJECT_NAME}.so")
message("shared lib ${pqtree}")


# Installation
# see https://stackoverflow.com/a/49863065
include(GNUInstallDirs)

target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_${CMAKE_CXX_STANDARD})
set_target_properties(${PROJECT_NAME} PROPERTIES
        VERSION ${PROJECT_VERSION}
        SOVERSION 1)
target_include_directories(${PROJECT_NAME} PUBLIC
					   ${PCTree_INCLUDE_DIRS}
					   ${Julia_INCLUDE_DIRS}
					   ${CXXWRAP_INCLUDE_DIRS}
					   $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        				   $<INSTALL_INTERFACE:include>)

message("install lib $ENV{DESTDIR}  ${CMAKE_INSTALL_LIBDIR}")
install(TARGETS ${PROJECT_NAME} EXPORT PCTreeConfig
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        LIBRARY DESTINATION ${PROJECT_NAME}/lib
        RUNTIME DESTINATION ${PROJECT_NAME}/bin
	)
#install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/${PROJECT_NAME})

install(EXPORT PCTreeConfig DESTINATION cmake)

export(TARGETS ${PROJECT_NAME} FILE ${PROJECT_NAME}Config.cmake)


