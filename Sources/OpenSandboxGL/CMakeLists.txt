project(OpenSandboxGL LANGUAGES CXX)

file(GLOB_RECURSE OPENSANDBOXGL_SRC CONFIGURE_DEPENDS "src/*.cpp" "src/*.h")
file(GLOB_RECURSE OPENSANDBOXGL_INC CONFIGURE_DEPENDS "include/*.h" "include/*.inl")

source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/src     PREFIX "src"     FILES ${OPENSANDBOXGL_SRC})
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/include PREFIX "include" FILES ${OPENSANDBOXGL_INC})

add_library(OpenSandboxGL STATIC ${OPENSANDBOXGL_SRC} ${OPENSANDBOXGL_INC})

set_target_properties(OpenSandboxGL PROPERTIES
    FOLDER "Libraries"
)

target_compile_features(OpenSandboxGL PUBLIC cxx_std_20)

target_link_libraries(OpenSandboxGL
    PUBLIC
        glm::glm
        glad
)

target_include_directories(OpenSandboxGL
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)
