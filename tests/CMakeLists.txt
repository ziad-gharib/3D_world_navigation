cmake_minimum_required(VERSION 3.14)
project(PlayerCollisionChecks C CXX)
set(CMAKE_CXX_STANDARD 17)
get_filename_component(ROOT "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)

# The harness supplies keyboard state; do not link the normal input manager or main.
add_executable(PlayerCollisionChecks
    player_collision_checks.cpp
    ${ROOT}/src/glad.c
    ${ROOT}/src/Member1_Core/WindowManager.cpp
    ${ROOT}/src/Member1_Core/Shader.cpp
    ${ROOT}/src/Member1_Core/Mesh.cpp
    ${ROOT}/src/Member1_Core/Model.cpp
    ${ROOT}/src/Member1_Core/Scene1Builder.cpp
    ${ROOT}/src/Member2_NavigationUI/Player.cpp
    ${ROOT}/src/Member2_NavigationUI/Collision.cpp
    ${ROOT}/src/Member2_NavigationUI/Camera.cpp
    ${ROOT}/src/Member3_LightingHorror/HorrorController.cpp
    ${ROOT}/src/Member4_InteractionsScene2/InteractionSystem.cpp
    ${ROOT}/src/Member4_InteractionsScene2/Scene2Builder.cpp)
target_include_directories(PlayerCollisionChecks PRIVATE ${ROOT}/src ${ROOT}/include ${ROOT}/External/include ${ROOT})
target_compile_definitions(PlayerCollisionChecks PRIVATE NOMINMAX WORLDNAV_HAS_ASSIMP=1)
if(MSVC)
    target_link_libraries(PlayerCollisionChecks PRIVATE ${ROOT}/lib/glfw3.lib
        ${ROOT}/External/lib/assimp-vc143-mt.lib opengl32 winmm)
    target_link_options(PlayerCollisionChecks PRIVATE $<$<CONFIG:Debug>:/NODEFAULTLIB:msvcrt.lib>)
    add_custom_command(TARGET PlayerCollisionChecks POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${ROOT}/External/bin/assimp-vc143-mt.dll $<TARGET_FILE_DIR:PlayerCollisionChecks>)
else()
    find_package(OpenGL REQUIRED)
    find_package(glfw3 3.3 CONFIG REQUIRED)
    find_package(assimp CONFIG REQUIRED)
    target_link_libraries(PlayerCollisionChecks PRIVATE glfw OpenGL::GL assimp::assimp)
endif()
enable_testing()
add_test(NAME PlayerCollisions COMMAND PlayerCollisionChecks)
set_tests_properties(PlayerCollisions PROPERTIES WORKING_DIRECTORY ${ROOT} TIMEOUT 90)
