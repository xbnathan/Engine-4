cmake_minimum_required(VERSION 3.25)

project(Engine4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# collects resource files and packages them into ZIP archive
file(GLOB_RECURSE ENGINE4_RESOURCE_FILES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Resources/*")

set(ENGINE4_RESOURCE_ZIP "${CMAKE_CURRENT_BINARY_DIR}/Resources.zip")
add_custom_command(OUTPUT "${ENGINE4_RESOURCE_ZIP}"
    COMMAND ${CMAKE_COMMAND} -E tar cf "${ENGINE4_RESOURCE_ZIP}" --format=zip -- Resources
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    DEPENDS ${engine4_RESOURCE_FILES}
    VERBATIM
)
add_custom_target(Engine4Resources DEPENDS "${ENGINE4_RESOURCE_ZIP}")

# SDL3
# builds SDL3 as a shared library without its static library, tests or examples
set(SDL_SHARED ON CACHE BOOL "Build shared SDL3" FORCE)
set(SDL_STATIC OFF CACHE BOOL "Do not build static SDL3" FORCE)

set(SDL_TEST_LIBRARY OFF CACHE BOOL "Do not build SDL3 test support" FORCE)
set(SDL_TESTS OFF CACHE BOOL "Do not build SDL3 tests" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "Do not build SDL3 examples" FORCE)

# downloads SDL3 from its Git repository and makes it available to the project
# only downloads the specified version without retrieving the full commit history
FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.4.16
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(SDL3)

# spdlog - engine logging
FetchContent_Declare(
    spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG v1.17.0
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(spdlog)

# NASM
# set path to vendored NASM installation
set(ENGINE4_NASM_PATH "${CMAKE_CURRENT_SOURCE_DIR}/Vendor/NASM")

set(ENGINE4_NASM_EXECUTABLE "${ENGINE4_NASM_PATH}/nasm.exe")

if(NOT EXISTS "${ENGINE4_NASM_EXECUTABLE}")
    message(FATAL_ERROR "NASM was not found in the Vendor directory.")
endif()

set(CMAKE_ASM_NASM_COMPILER "${ENGINE4_NASM_EXECUTABLE}" CACHE FILEPATH "NASM compiler" FORCE)
set(ENV{NASM_PATH} "${ENGINE4_NASM_PATH}")

# Perl
# set path to vendored Perl .exe
set(ENGINE4_PERL_EXECUTABLE "${CMAKE_CURRENT_SOURCE_DIR}/Vendor/perl/perl/perl_bin/perl.exe")

if(NOT EXISTS "${ENGINE4_PERL_EXECUTABLE}")
    message(FATAL_ERROR "Perl was not found in the Vendor directory.")
endif()

set(PERL_EXECUTABLE "${ENGINE4_PERL_EXECUTABLE}" CACHE FILEPATH "Perl executable" FORCE)

# SDL3_image - supported image formats
set(SDLIMAGE_AVIF ON CACHE BOOL "" FORCE)
set(SDLIMAGE_BMP ON CACHE BOOL "" FORCE)
set(SDLIMAGE_GIF ON CACHE BOOL "" FORCE)
set(SDLIMAGE_JPG ON CACHE BOOL "" FORCE)
set(SDLIMAGE_PNG ON CACHE BOOL "" FORCE)
set(SDLIMAGE_SVG ON CACHE BOOL "" FORCE)
set(SDLIMAGE_TGA ON CACHE BOOL "" FORCE)
set(SDLIMAGE_TIF ON CACHE BOOL "" FORCE)
set(SDLIMAGE_WEBP ON CACHE BOOL "" FORCE)

set(SDLIMAGE_BACKEND_STB ON CACHE BOOL "" FORCE)
set(SDLIMAGE_VENDORED ON CACHE BOOL "" FORCE)
set(SDLIMAGE_STRICT ON CACHE BOOL "" FORCE)

set(SDLIMAGE_DEPS_SHARED OFF CACHE BOOL "Statically link image dependencies" FORCE)
set(SDLIMAGE_WEBP_SHARED OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_AVIF_SHARED OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_TIF_SHARED OFF CACHE BOOL "" FORCE)

set(DAV1D_ASM ON CACHE BOOL "" FORCE)

# SDL3_image and required submodules
FetchContent_Declare(
    SDL3_image
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_image.git
    GIT_TAG release-3.4.8
    GIT_SHALLOW TRUE
    GIT_SUBMODULES_RECURSE TRUE
)

FetchContent_MakeAvailable(SDL3_image)

# miniz - ZIP archive reading
FetchContent_Declare(miniz
    GIT_REPOSITORY https://github.com/richgel999/miniz.git
    GIT_TAG 3.1.0
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(miniz)

# Box2D - 2D physics 
FetchContent_Declare(
    box2d
    GIT_REPOSITORY https://github.com/erincatto/box2d
    GIT_TAG v3.2.0
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(box2d)

# Dear ImGui - debugging
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui
    GIT_TAG v1.93.0
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(imgui)

# ImTerm - terminal interface used by engine console
set(IMTERM_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Vendor/ImTerm/include")

# nlohmann JSON - serialising and loading scenes
FetchContent_Declare(
    nlohmannJSON    
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.12.0
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(nlohmannJSON)

# create game library
add_library(Game STATIC Game/src/Game.cpp)

# create engine shared library
add_library(Engine SHARED
    Engine/src/Engine.cpp
    Engine/src/Renderer.cpp
    Engine/src/TextureSDL.cpp

    Engine/src/Debug/Console.cpp

    Engine/include/Engine4/Component.h
    Engine/include/Engine4/GameObject.h
    Engine/include/Engine4/Transform.h

    Engine/src/Sprite.cpp
    Engine/src/Input.cpp
    Engine/src/PhysicsSystem.cpp

    Engine/src/Scene.cpp
    Engine/include/Engine4/SceneSerialiser.h
    Engine/src/SceneSerialiser.cpp
    
    Engine/src/ResourceManager.cpp
    Engine/src/DFS.cpp
    Engine/src/ZFS.cpp
    Engine/src/VFS.cpp

    Engine/src/AudioSystem.cpp

    Engine/src/Camera.cpp

    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_sdlrenderer3.cpp
)

# export engine symbols when building on Windows
set_target_properties(Engine PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)

# create logging library
add_library(Log SHARED Log/src/Log.cpp)

# create game and editor .exes
add_executable(Engine4Game GameApp/src/Engine4Game.cpp)
add_executable(Engine4Editor EditorApp/src/Engine4Editor.cpp)

# configures Windows executables to use standard console entry point
if(WIN32)
    set_target_properties(Engine4Game PROPERTIES WIN32_EXECUTABLE TRUE)
    target_link_options(Engine4Game PRIVATE "/ENTRY:mainCRTStartup")

    set_target_properties(Engine4Editor PROPERTIES WIN32_EXECUTABLE TRUE)
    target_link_options(Engine4Editor PRIVATE "/ENTRY:mainCRTStartup")
endif()

# configures public include directories for engine
target_include_directories(Engine PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)

target_include_directories(Engine PUBLIC Engine/include)
target_include_directories(Game PUBLIC Game/include)

target_include_directories(Log PUBLIC Log/include ${CMAKE_CURRENT_SOURCE_DIR}/Engine/include)


target_include_directories(Engine PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    ${CMAKE_CURRENT_SOURCE_DIR}/Engine/include
)

target_include_directories(Game PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Game/include
)

target_include_directories(Log PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Log/include
    ${CMAKE_CURRENT_SOURCE_DIR}/Engine/include
)

# add ImGui and ImTerm include directories
target_include_directories(Engine PUBLIC
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
    ${IMTERM_INCLUDE_DIR}
)

# link logging dependencies
target_link_libraries(Log PUBLIC spdlog::spdlog)

# link the engine to the game library
target_link_libraries(Game PUBLIC Engine)

target_link_libraries(Game PRIVATE nlohmann_json::nlohmann_json)

target_link_libraries(Engine PUBLIC Log)

# link game and editor executables to game library
target_link_libraries(Engine4Game PRIVATE Game)

target_link_libraries(Engine4Editor PRIVATE Game)

# link private engine dependencies
target_link_libraries(Engine PRIVATE
    spdlog::spdlog
    miniz
    nlohmann_json::nlohmann_json
)

# link public engine dependencies
target_link_libraries(Engine PUBLIC 
    box2d
    SDL3::SDL3
    SDL3_image::SDL3_image
)

# defines export macros when building shared libraries
target_compile_definitions(Engine PRIVATE ENGINE_BUILD_DLL )
target_compile_definitions(Log PRIVATE LOG_BUILD_DLL)

# copy resources and runtime dependencies beside each executable
foreach(app_target IN ITEMS Engine4Game Engine4Editor)
    add_custom_target(${app_target}Resources
        COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:${app_target}>"
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/Resources" "$<TARGET_FILE_DIR:${app_target}>/Resources"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${ENGINE4_RESOURCE_ZIP}" "$<TARGET_FILE_DIR:${app_target}>/Resources.zip"
        DEPENDS Engine4Resources
        VERBATIM
    )

    add_dependencies(${app_target} ${app_target}Resources)

    # copy required DLL files beside executable on Windows
    if(WIN32)
        add_custom_command(TARGET ${app_target} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy
                "$<TARGET_RUNTIME_DLLS:${app_target}>"
                "$<TARGET_FILE_DIR:${app_target}>"
            COMMAND_EXPAND_LISTS
            VERBATIM
            COMMENT "Staging runtime DLL dependencies for ${app_target}"
        )

        add_custom_command(TARGET ${app_target} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "$<TARGET_FILE:SDL3::SDL3>" "$<TARGET_FILE_DIR:${app_target}>"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "$<TARGET_FILE:SDL3_image::SDL3_image>" "$<TARGET_FILE_DIR:${app_target}>"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "$<TARGET_FILE:miniz>" "$<TARGET_FILE_DIR:${app_target}>"
            VERBATIM
        )
    endif()
endforeach()
