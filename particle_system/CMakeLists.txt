add_library(particle_system)

set(PARTICLE_SOURCES PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src/particle.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/particle.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/CollisionGrid.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/CollisionGrid.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Physics.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Physics.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ParticleScene.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ParticleScene.cpp)

target_sources(particle_system PRIVATE
    ${PARTICLE_SOURCES}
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
