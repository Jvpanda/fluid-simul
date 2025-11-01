add_library(particle_system)

set(PARTICLE_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/particle.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/particle.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/CollisionGrid.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/CollisionGrid.cpp)

target_sources(particle_system PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src/particle.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/particle.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/CollisionGrid.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/CollisionGrid.cpp
)
# add_library(glm INTERFACE)
# target_include_directories(glm INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include/glm)


target_include_directories(particle_system
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)
target_link_libraries(particle_system
    PUBLIC
    rendering
    glm
)
