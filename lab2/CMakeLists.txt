cmake_minimum_required(VERSION 3.16)
project(ConstructionCompany)

file(GLOB_RECURSE CONSTRUCTION_SOURCES CONFIGURE_DEPENDS src/*.cpp)

add_library(construction_lib ${CONSTRUCTION_SOURCES})
target_include_directories(construction_lib PUBLIC
    include
    include/core
    include/customer
    include/staff
    include/materials
    include/equipment
    include/projects
    include/finance
    include/safety
    include/company
)
target_compile_options(construction_lib PRIVATE -Wall -Wextra -Wpedantic)


add_executable(construction_cli cli/main.cpp)
target_link_libraries(construction_cli PRIVATE construction_lib)
target_compile_options(construction_cli PRIVATE -Wall -Wextra -Wpedantic)

find_package(Catch2 3 QUIET)
if(NOT Catch2_FOUND)
    message(STATUS "Catch2 v3 not found in the system, downloading it")
    include(FetchContent)
    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.5.2
    )
    FetchContent_MakeAvailable(Catch2)
endif()
file(GLOB TEST_SOURCES CONFIGURE_DEPENDS tests/*.cpp)

add_library(construction_lib_cov STATIC ${CONSTRUCTION_SOURCES})
target_include_directories(construction_lib_cov PUBLIC
    include
    include/core
    include/customer
    include/staff
    include/materials
    include/equipment
    include/projects
    include/finance
    include/safety
    include/company
)
target_compile_options(construction_lib_cov PRIVATE -Wall -Wextra -Wpedantic --coverage -O0 -g)
target_link_options(construction_lib_cov INTERFACE --coverage)

enable_testing()
add_executable(construction_tests ${TEST_SOURCES})
target_link_libraries(construction_tests PRIVATE construction_lib_cov Catch2::Catch2WithMain)
target_compile_options(construction_tests PRIVATE --coverage -O0 -g)
add_test(NAME construction_tests COMMAND construction_tests)