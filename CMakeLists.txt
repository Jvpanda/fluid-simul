cmake_minimum_required(VERSION 3.10)
project("FluidParticleSimulation")

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

add_subdirectory(${PROJECT_SOURCE_DIR}/external/glfw-3.4)
find_package(OpenGL REQUIRED)

add_library(glm INTERFACE)
target_include_directories(glm INTERFACE ${PROJECT_SOURCE_DIR}/include/glm)

# Set ImGui sources
set(IMGUI_DIR ${PROJECT_SOURCE_DIR}/external/imgui-docking)

set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    ${IMGUI_DIR}/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/imgui_impl_opengl3.cpp
)

include_directories(
    ${IMGUI_DIR}
	SYSTEM ${PROJECT_SOURCE_DIR}/include/glad/include/

)

set(PROJECT_SOURCES
	include/glad/src/glad.c
    src/main.cpp
    src/particle.h
    src/particle.cpp
    src/rendering/mainSetup.h
    src/rendering/mainSetup.cpp
    src/rendering/shader.h
    src/rendering/shader.cpp
    src/rendering/CircleRenderer.h
    src/rendering/CircleRenderer.cpp
    src/rendering/ImGuiWindows.cpp
    src/rendering/ImGuiWindows.h
    src/CollisionGrid.h
    src/CollisionGrid.cpp)

add_executable(execBinary ${PROJECT_SOURCES} ${IMGUI_SOURCES})

target_link_libraries(execBinary
	glfw
	OpenGL::GL
	gdi32
	glm
)
