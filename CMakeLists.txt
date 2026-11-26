cmake_minimum_required(VERSION 3.14)
project(Pickle VERSION 1.1.0 LANGUAGES CXX)

# Header-only library
add_library(pickle INTERFACE)
add_library(Pickle::pickle ALIAS pickle)
target_include_directories(pickle INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:include>)
target_compile_features(pickle INTERFACE cxx_std_11)

install(FILES pickle.h pickleException.h DESTINATION include)

# Examples and tests are only built when this is the top-level project.
if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
    enable_testing()

    add_executable(dump_example examples/dump_example.cpp)
    target_link_libraries(dump_example PRIVATE Pickle::pickle)
    add_executable(load_example examples/load_example.cpp)
    target_link_libraries(load_example PRIVATE Pickle::pickle)

    add_executable(test_pickle tests/test_pickle.cpp)
    target_link_libraries(test_pickle PRIVATE Pickle::pickle)
    if(MSVC)
        target_compile_options(test_pickle PRIVATE /W4)
    else()
        target_compile_options(test_pickle PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME pickle COMMAND test_pickle)
endif()
