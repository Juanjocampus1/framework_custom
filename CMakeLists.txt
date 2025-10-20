cmake_minimum_required(VERSION 3.15)
project(DesktopFramework VERSION 1.0.0 LANGUAGES CXX)

# Configuración C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Opciones de compilación
option(BUILD_EXAMPLES "Build example applications" ON)
option(BUILD_SHARED_LIBS "Build shared libraries" OFF)

# Archivos fuente del framework
set(FRAMEWORK_SOURCES
    src/core/Application.cpp
    src/core/Components.cpp
    src/core/UIBuilder.cpp
    src/window/Window.cpp
    src/renderer/Renderer.cpp
    src/renderer/HTMLParser.cpp
    src/renderer/CSSParser.cpp
    src/renderer/RenderTree.cpp
)

set(FRAMEWORK_HEADERS
    include/Application.h
    include/Components.h
    include/UIBuilder.h
    include/Window.h
    include/Renderer.h
    include/HTMLParser.h
    include/CSSParser.h
    include/RenderTree.h
)

# Crear la librería
add_library(DesktopFramework ${FRAMEWORK_SOURCES} ${FRAMEWORK_HEADERS})

# Directorios de include
target_include_directories(DesktopFramework
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Dependencias específicas de la plataforma
if(WIN32)
    target_link_libraries(DesktopFramework PRIVATE
        user32
        gdi32
        kernel32
    )
    target_compile_definitions(DesktopFramework PRIVATE _WIN32)
elseif(UNIX AND NOT APPLE)
    find_package(X11 REQUIRED)
    target_link_libraries(DesktopFramework PRIVATE
        X11::X11
    )
    target_compile_definitions(DesktopFramework PRIVATE __linux__)
elseif(APPLE)
    # macOS frameworks
    find_library(COCOA_FRAMEWORK Cocoa)
    target_link_libraries(DesktopFramework PRIVATE
        ${COCOA_FRAMEWORK}
    )
    target_compile_definitions(DesktopFramework PRIVATE __APPLE__)
endif()

# Flags de compilación
if(MSVC)
    target_compile_options(DesktopFramework PRIVATE /W4)
else()
    target_compile_options(DesktopFramework PRIVATE -Wall -Wextra -pedantic)
endif()

# Build examples
if(BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

# Instalación
install(TARGETS DesktopFramework
    EXPORT DesktopFrameworkTargets
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
)

install(DIRECTORY include/
    DESTINATION include
    FILES_MATCHING PATTERN "*.h"
)

# Export configuration
install(EXPORT DesktopFrameworkTargets
    FILE DesktopFrameworkTargets.cmake
    NAMESPACE DesktopFramework::
    DESTINATION lib/cmake/DesktopFramework
)

# Print build information
message(STATUS "DesktopFramework Configuration:")
message(STATUS "  Version: ${PROJECT_VERSION}")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Build Examples: ${BUILD_EXAMPLES}")
message(STATUS "  Shared Libraries: ${BUILD_SHARED_LIBS}")
