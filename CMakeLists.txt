cmake_minimum_required(VERSION 3.21)

# the project
set(LIB_NAME FireworkCloud)
project(${LIB_NAME} VERSION 0.1.0 LANGUAGES CXX)
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

# the library
file(GLOB_RECURSE LIB_SRC_FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cc")
add_library(${LIB_NAME} ${LIB_SRC_FILES})
add_library(${LIB_NAME}::${LIB_NAME} ALIAS ${LIB_NAME})
target_include_directories(${LIB_NAME} PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_include_directories(${LIB_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/internal")
target_compile_features(${LIB_NAME} PRIVATE cxx_std_20)
set_target_properties(${LIB_NAME} PROPERTIES
    EXPORT_NAME ${LIB_NAME}
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR})

# the dependency
find_package(CoACD CONFIG REQUIRED HINTS "$ENV{HOME}/Lib/CoACD")
target_link_libraries(${LIB_NAME} PRIVATE CoACD::_coacd)

# install and export
if(PROJECT_IS_TOP_LEVEL)
    install(TARGETS ${LIB_NAME} EXPORT ${LIB_NAME}Targets
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
    install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

    configure_package_config_file(
        "cmake/${LIB_NAME}Config.cmake.in"
        "${CMAKE_CURRENT_BINARY_DIR}/${LIB_NAME}Config.cmake"
        INSTALL_DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/${LIB_NAME}")
    write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/${LIB_NAME}ConfigVersion.cmake"
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY SameMajorVersion)

    install(EXPORT ${LIB_NAME}Targets
        FILE ${LIB_NAME}Targets.cmake
        NAMESPACE ${LIB_NAME}::
        DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/${LIB_NAME}")
    install(FILES
        "${CMAKE_CURRENT_BINARY_DIR}/${LIB_NAME}Config.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/${LIB_NAME}ConfigVersion.cmake"
        DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/${LIB_NAME}")

    enable_testing()
    add_subdirectory(test)
endif()
