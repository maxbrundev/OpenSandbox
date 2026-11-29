project(OpenSandbox LANGUAGES CXX)

file(GLOB_RECURSE OPENSANDBOX_SRC CONFIGURE_DEPENDS "src/*.cpp" "src/*.h")
file(GLOB_RECURSE OPENSANDBOX_INC CONFIGURE_DEPENDS "include/*.h" "include/*.inl")

source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/src     PREFIX "src"     FILES ${OPENSANDBOX_SRC})
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/include PREFIX "include" FILES ${OPENSANDBOX_INC})

add_library(OpenSandbox STATIC ${OPENSANDBOX_SRC} ${OPENSANDBOX_INC})

set_target_properties(OpenSandbox PROPERTIES
    FOLDER "Libraries"
)

target_link_libraries(OpenSandbox
    PUBLIC
        OpenSandboxGL
        imgui
    PRIVATE
        glfw
)

target_include_directories(OpenSandbox
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)
