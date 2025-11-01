# Rendering module
add_library(rendering)

# --- GLFW ---
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/external/glfw-3.4)

# --- OpenGL ---
find_package(OpenGL REQUIRED)

# --- GLM ---
add_library(glm INTERFACE)
target_include_directories(glm INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include/glm)

# --- IMGUI Setup ---
set(IMGUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/external/imgui-docking)

set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    ${IMGUI_DIR}/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/imgui_impl_opengl3.cpp
)

# --- GLAD Setup ---
set(GLAD_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/include/glad/src/glad.c)
set(GLAD_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include/glad/include)

# --- Rendering sources ---
target_sources(rendering PRIVATE
    ${IMGUI_SOURCES}
    ${GLAD_SOURCES}
    ${CMAKE_CURRENT_SOURCE_DIR}/src/mainSetup.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/mainSetup.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/shader.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/shader.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/CircleRenderer.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/CircleRenderer.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ImGuiWindows.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ImGuiWindows.h
)

# --- INCLUDES ---

target_include_directories(rendering
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${IMGUI_DIR}
        ${GLAD_INCLUDE_DIR}
)

target_link_libraries(rendering
    PUBLIC
        particle_system
        glm
        glfw
        OpenGL::GL
)
