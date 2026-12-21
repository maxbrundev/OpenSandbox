project(Sandbox LANGUAGES CXX)

file(GLOB_RECURSE SANDBOX_SRC CONFIGURE_DEPENDS "src/*.cpp" "src/*.h")
file(GLOB_RECURSE SANDBOX_INC CONFIGURE_DEPENDS "include/*.h")
file(GLOB_RECURSE SANDBOX_SHADERS CONFIGURE_DEPENDS "Resources/Shaders/*")

source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/src       PREFIX "src"       FILES ${SANDBOX_SRC})
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/include   PREFIX "include"   FILES ${SANDBOX_INC})
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/Resources PREFIX "Resources" FILES ${SANDBOX_SHADERS})
source_group(""                                                            FILES main.cpp)

add_executable(Sandbox main.cpp ${SANDBOX_SRC} ${SANDBOX_INC} ${SANDBOX_SHADERS})

set_target_properties(Sandbox PROPERTIES
    FOLDER "Applications"
    VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(Sandbox
    PRIVATE
        OpenSandbox
)

target_include_directories(Sandbox
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_definitions(Sandbox PRIVATE SANDBOX_SHADERS_PATH="Resources/Shaders/")

add_custom_command(TARGET Sandbox POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_CURRENT_SOURCE_DIR}/Resources $<TARGET_FILE_DIR:Sandbox>/Resources
)
