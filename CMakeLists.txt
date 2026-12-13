cmake_minimum_required(VERSION 3.16)

project(readg3iter LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(readg3iter main.cpp readg3iterfile.h readg3iterfile.cpp)
add_executable(gama-g3-iter gama-g3-iter.cpp readg3iterfile.h readg3iterfile.cpp)

include(GNUInstallDirs)
install(TARGETS readg3iter gama-g3-iter
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

#include(CTest)                 # enable_testing() + BUILD_TESTING option
#if(BUILD_TESTING)
#    add_subdirectory(tests)
#endif()
