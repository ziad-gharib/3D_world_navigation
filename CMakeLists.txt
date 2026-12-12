cmake_minimum_required(VERSION 3.14)
project(WorldNav3D C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(WORLDNAV_USE_ASSIMP "Enable Assimp model importing" ON)

set(SOURCES
    src/glad.c
    src/main.cpp

    # Shared Contracts
    src/Shared/Types.h
    src/Shared/Scene.h

    # Member 1: Core, Loader & Scene 1
    src/Member1_Core/WindowManager.h
    src/Member1_Core/WindowManager.cpp
    src/Member1_Core/Shader.h
    src/Member1_Core/Shader.cpp
    src/Member1_Core/Mesh.h
    src/Member1_Core/Mesh.cpp
    src/Member1_Core/Model.h
    src/Member1_Core/Model.cpp
    src/Member1_Core/Scene1Builder.h
    src/Member1_Core/Scene1Builder.cpp

    # Member 2: Navigation, Cameras & UI
    src/Member2_NavigationUI/InputManager.h
    src/Member2_NavigationUI/InputManager.cpp
    src/Member2_NavigationUI/Player.h
    src/Member2_NavigationUI/Player.cpp
    src/Member2_NavigationUI/Collision.h
    src/Member2_NavigationUI/Collision.cpp
    src/Member2_NavigationUI/Camera.h
    src/Member2_NavigationUI/Camera.cpp
    src/Member2_NavigationUI/UIManager.h
    src/Member2_NavigationUI/UIManager.cpp

    # Member 3: Lighting & Horror
    src/Member3_LightingHorror/LightManager.h
    src/Member3_LightingHorror/LightManager.cpp
    src/Member3_LightingHorror/HorrorController.h
    src/Member3_LightingHorror/HorrorController.cpp

    # Member 4: Interactions & Scene 2
    src/Member4_InteractionsScene2/InteractionSystem.h
    src/Member4_InteractionsScene2/InteractionSystem.cpp
    src/Member4_InteractionsScene2/Scene2Builder.h
    src/Member4_InteractionsScene2/Scene2Builder.cpp

    # Bonus Audio
    src/Audio/AudioManager.h
    src/Audio/AudioManager.cpp
)

if(NOT MSVC)
    find_package(OpenGL REQUIRED)
    find_package(glfw3 3.3 CONFIG REQUIRED)
endif()

add_executable(WorldNav3D ${SOURCES})

target_include_directories(WorldNav3D PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/External/include"
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

if(MSVC)
    if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
        message(FATAL_ERROR "The bundled GLFW library is x64. Configure with -A x64.")
    endif()
    target_link_libraries(WorldNav3D PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/lib/glfw3.lib"
        opengl32
        winmm
    )
    target_compile_definitions(WorldNav3D PRIVATE NOMINMAX)
    target_link_options(WorldNav3D PRIVATE $<$<CONFIG:Debug>:/NODEFAULTLIB:msvcrt.lib>)
    target_compile_options(WorldNav3D PRIVATE /W3 /permissive-)
else()
    target_link_libraries(WorldNav3D PRIVATE glfw OpenGL::GL)
    target_compile_options(WorldNav3D PRIVATE -Wall -Wextra)
endif()

if(WORLDNAV_USE_ASSIMP)
    if(MSVC)
        set(ASSIMP_LIBRARY "${CMAKE_CURRENT_SOURCE_DIR}/External/lib/assimp-vc143-mt.lib")
        set(ASSIMP_DLL "${CMAKE_CURRENT_SOURCE_DIR}/External/bin/assimp-vc143-mt.dll")

        # Assimp headers use the External/include path added above.
        if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/External/include/assimp/Importer.hpp"
            OR NOT EXISTS "${ASSIMP_LIBRARY}" OR NOT EXISTS "${ASSIMP_DLL}")
            message(FATAL_ERROR "Bundled Assimp files are missing. Restore External/include/assimp, External/lib, and External/bin.")
        endif()

        target_link_libraries(WorldNav3D PRIVATE "${ASSIMP_LIBRARY}")
        add_custom_command(TARGET WorldNav3D POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${ASSIMP_DLL}"
                "$<TARGET_FILE_DIR:WorldNav3D>"
            VERBATIM
        )
    else()
        find_package(assimp CONFIG REQUIRED)
        target_link_libraries(WorldNav3D PRIVATE assimp::assimp)
    endif()

    target_compile_definitions(WorldNav3D PRIVATE WORLDNAV_HAS_ASSIMP=1)
endif()

add_custom_command(TARGET WorldNav3D POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders"
        "$<TARGET_FILE_DIR:WorldNav3D>/shaders"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:WorldNav3D>/assets"
)
