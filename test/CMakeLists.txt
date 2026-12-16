# the GTest
find_package(GTest QUIET)
if(NOT GTest_FOUND)
    include(FetchContent)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.tar.gz
        URL_HASH SHA256=8ad598c73ad796e0d8280b082cebd82a630d73e73cd3c70057938a6501bba5d7)
    FetchContent_MakeAvailable(googletest)
endif()

# the test project
add_executable(UnitTest
    "${CMAKE_CURRENT_SOURCE_DIR}/src/test.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/test_shape_decomposer.cc")
target_link_libraries(UnitTest PRIVATE FireworkCloud::FireworkCloud GTest::gtest_main)
target_compile_definitions(UnitTest PRIVATE FC_TEST_ASSET_DIR="${PROJECT_SOURCE_DIR}/asset/test")

# register tests
include(GoogleTest)
gtest_discover_tests(UnitTest)
