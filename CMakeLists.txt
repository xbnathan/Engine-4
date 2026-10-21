cmake_minimum_required(VERSION 3.24)

project(NeoGrengine)

include(FetchContent)

# SDL3
# We want to build SDL3 as a shared library (DLL), and we don't need the static library, tests, or examples.
set(SDL_SHARED ON CACHE BOOL "Build shared SDL3" FORCE)
set(SDL_STATIC OFF CACHE BOOL "Do not build static SDL3" FORCE)

set(SDL_TEST_LIBRARY OFF CACHE BOOL "Do not build SDL3 test support" FORCE)
set(SDL_TESTS OFF CACHE BOOL "Do not build SDL3 tests" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "Do not build SDL3 examples" FORCE)

# FetchContent will download SDL3 from the specified Git repository and tag, and make it available for linking in our project.
# Give it a meaningful name, tell us where to find it and which version, and don’t get the full commit history
FetchContent_Declare(
	SDL3
	GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
	GIT_TAG release-3.4.16
	GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(SDL3)

# 
# 
set(SPDLOG_BUILD_SHARED OFF CACHE BOOL "Build static SPDLOG" FORCE)
set(SPDLOG_BUILD_PIC ON CACHE BOOL "Enable position independent code" FORCE)

set(SPDLOG_TESTS OFF CACHE BOOL "Do not build SPDLOG tests" FORCE)
set(SPDLOG_EXAMPLES OFF CACHE BOOL "Do not build SPDLOG examples" FORCE)
set(SPDLOG_BUILD_BENCH OFF CACHE BOOL "Do not build SPDLOG benchmarks" FORCE)

# 
# 
FetchContent_Declare(
	spdlog
	GIT_REPOSITORY https://github.com/gabime/spdlog.git
	GIT_TAG v1.17.0
	GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(spdlog)

set(DAV1D_ASM OFF CACHE BOOL "Disable dav1d assembly" FORCE)
set(AOM_TARGET_CPU generic CACHE STRING "Disable libaom assembly optimisations" FORCE)
set(SDLIMAGE_AVIF OFF CACHE BOOL "Disable AVIF support" FORCE)

set(ENABLE_NASM OFF CACHE BOOL "Disable NASM" FORCE)
set(ENABLE_YASM OFF CACHE BOOL "Disable YASM" FORCE)

set(SDL3IMAGE_SHARED ON CACHE BOOL "Build SDL3_image shared library" FORCE)
set(SDL3IMAGE_STATIC OFF CACHE BOOL "Do not build SDL3_image static library" FORCE)

FetchContent_Declare(
    SDL3_image
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_image.git
    GIT_TAG release-3.4.8
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(SDL3_image)

add_library(Game STATIC Game/src/Game.cpp)

add_library(Engine SHARED
    Engine/src/Engine.cpp
    Engine/src/Renderer.cpp
    Engine/src/TextureSDL.cpp
    Engine/include/Neo/Component.h
    Engine/include/Neo/GameObject.h
    Engine/include/Neo/Transform.h
)

add_library(Log STATIC Log/src/Log.cpp)

add_executable(NeoGame GameApp/src/NeoGame.cpp)
add_executable(NeoEditor EditorApp/src/NeoEditor.cpp)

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

target_link_libraries(Engine PRIVATE
    SDL3::SDL3
    SDL3_image::SDL3_image
    spdlog::spdlog
)

target_link_libraries(Log PUBLIC spdlog::spdlog)

target_link_libraries(Game PUBLIC Engine)

target_link_libraries(Engine PUBLIC Log)

target_link_libraries(NeoGame PRIVATE Game)

target_link_libraries(NeoEditor PRIVATE Game)

target_compile_definitions(Engine PRIVATE ENGINE_BUILD_DLL )

if(WIN32)
    foreach(app_target IN ITEMS NeoGame NeoEditor)
        add_custom_command(TARGET ${app_target} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy
                "$<TARGET_RUNTIME_DLLS:${app_target}>"
                "$<TARGET_FILE_DIR:${app_target}>"
            COMMAND_EXPAND_LISTS
            VERBATIM
            COMMENT "Staging runtime DLL dependencies for ${app_target}"
        )
    endforeach()
endif()

add_custom_command(TARGET NeoGame POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/Game/Resources"
        "$<TARGET_FILE_DIR:NeoGame>/Resources"
)

add_custom_command(TARGET NeoEditor POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/Game/Resources"
        "$<TARGET_FILE_DIR:NeoEditor>/Resources"
)


