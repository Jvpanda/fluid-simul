cmake_minimum_required(VERSION 3.10)
project("FluidParticleSimulation")

add_subdirectory(renderer)
add_subdirectory(particle_system)

set(PROJECT_SOURCES
    src/main.cpp)

add_executable(execBinary ${PROJECT_SOURCES})

target_link_libraries(execBinary
    PUBLIC
    particle_system
    rendering
)
