# Ejemplo 1: Aplicación básica
add_executable(example_basic basic_app.cpp)
target_link_libraries(example_basic PRIVATE DesktopFramework)

# Ejemplo 2: Aplicación con HTML/CSS
add_executable(example_html html_app.cpp)
target_link_libraries(example_html PRIVATE DesktopFramework)

# Ejemplo 3: Aplicación completa
add_executable(example_full full_app.cpp)
target_link_libraries(example_full PRIVATE DesktopFramework)

# Ejemplo 4: Componentes
add_executable(example_components components_app.cpp)
target_link_libraries(example_components PRIVATE DesktopFramework)

# Ejemplo 5: UI Builder
add_executable(example_builder builder_app.cpp)
target_link_libraries(example_builder PRIVATE DesktopFramework)

# Ejemplo 6: DFX File Format
add_executable(example_dfx dfx_app.cpp)
target_link_libraries(example_dfx PRIVATE DesktopFramework)

# Test Simple
add_executable(test_simple test_simple.cpp)
target_link_libraries(test_simple PRIVATE DesktopFramework)

# Copiar archivos HTML/CSS si existen
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/assets)
    file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/assets 
         DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
endif()

# Copiar archivos .dfx
file(GLOB DFX_FILES "${CMAKE_CURRENT_SOURCE_DIR}/*.dfx")
if(DFX_FILES)
    file(COPY ${DFX_FILES}
         DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
endif()
