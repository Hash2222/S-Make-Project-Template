cmake_minimum_required(VERSION 3.31)
set(PROJECT_NAME S_Make_Project_Template)
project(${PROJECT_NAME})
set(CMAKE_CXX_STANDARD 23)

add_subdirectory(lib/S_Make) # Add S-Make as a subdirectory

S_generate_runtime_linkage_options(${PROJECT_NAME} OFF) # Produces S_MSVC_RUNTIME_LINKAGE and S_GCC_CLANG_RUNTIME_LINKAGE in the global scope
S_generate_vcpkg_triplet(VCPKG_TARGET_TRIPLET ${PROJECT_NAME} LINK_TYPE static MSVC_RUNTIME_LINKAGE ${S_MSVC_RUNTIME_LINKAGE}) # Generates a triplet for Vcpkg to use based on the environment

S_detect_vcpkg_toolchain(VCPKG_TOOLCHAIN_FILE) # Detect the Vcpkg toolchain
include(${VCPKG_TOOLCHAIN_FILE})

set(SOURCES
        src/main.cpp
        src/SdlApp.cpp
)
set(HEADERS
        include/S_Make_Project_Template/SdlApp.hpp
)

add_executable(S_Make_Project_Template
    ${SOURCES}
    ${HEADERS}
)

target_include_directories(${PROJECT_NAME} PRIVATE
        lib
        include
)

find_package(SDL2 CONFIG REQUIRED)
find_package(SDL2_ttf CONFIG REQUIRED)

target_link_libraries(${PROJECT_NAME} PRIVATE
        SDL2::SDL2
        SDL2::SDL2main
        SDL2_ttf::SDL2_ttf-static)

S_set_runtime_linkage_options(${PROJECT_NAME} ${S_MSVC_RUNTIME_LINKAGE} ${S_GCC_CLANG_RUNTIME_LINKAGE}) # Set the runtime linkage options based on variables produced by S_generate_runtime_linkage_options
S_set_release_optimizations(MSVC_TARGET_ARCH "AVX512") # Configure release optimizations, and pass in the target architecture (if left empty it will default) for the /arch:<architecture> optimization
S_set_windows_subsystem(${PROJECT_NAME}) # Set Windows subsystem in order to use WinMain to prevent terminal from appearing alongside the application window. Has no effect when used on Linux and macOS.

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(_patterns
            "${CMAKE_BINARY_DIR}/vcpkg_installed/*/debug/*.dll"
            "${CMAKE_BINARY_DIR}/vcpkg_installed/*/debug/lib/*.so"
    )
else()
    set(_patterns
            "${CMAKE_BINARY_DIR}/vcpkg_installed/*/bin/*.dll"
            "${CMAKE_BINARY_DIR}/vcpkg_installed/*/lib/*.so"
    )
endif()

set(ASSETS_SRC "${CMAKE_SOURCE_DIR}/assets")
set(ASSETS_DEST "${CMAKE_BINARY_DIR}/assets")

S_add_copy_target(
        TARGET_NAME copy_dependencies
        DESTINATION "${CMAKE_BINARY_DIR}"
        TYPE FILES
        GLOB_PATTERNS ${_patterns}
        MARK_AS_BYPRODUCTS ON
) # Copy the shared libraries and mark them as BYPRODUCTS to delete them on clean

S_add_copy_target(
        TARGET_NAME copy_assets
        SOURCE "${ASSETS_SRC}"
        DESTINATION "${ASSETS_DEST}"
        TYPE DIRECTORY
        MARK_AS_BYPRODUCTS ON
) # Copy the assets and mark them as BYPRODUCTS to delete them on clean