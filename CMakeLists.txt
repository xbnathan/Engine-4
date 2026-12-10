cmake_minimum_required(VERSION 3.25)

project(Engine4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

file(GLOB_RECURSE engine4_RESOURCE_FILES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Resources/*")
set(ENGINE4_RESOURCE_ZIP "${CMAKE_CURRENT_BINARY_DIR}/Resources.zip")
add_custom_command(OUTPUT "${ENGINE4_RESOURCE_ZIP}"
    COMMAND ${CMAKE_COMMAND} -E tar cf "${ENGINE4_RESOURCE_ZIP}" --format=zip -- Resources
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    DEPENDS ${ENGINE4_RESOURCE_FILES}
    VERBATIM
)
add_custom_target(Engine4Resources DEPENDS "${ENGINE4_RESOURCE_ZIP}")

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

FetchContent_Declare(
	spdlog
	GIT_REPOSITORY https://github.com/gabime/spdlog.git
	GIT_TAG v1.17.0
	GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(spdlog)

# NASM
set(ENGINE4_NASM_PATH "C:/Dev/Engine4/Vendor/NASM")
set(CMAKE_ASM_NASM_COMPILER "${ENGINE4_NASM_PATH}/nasm.exe" CACHE FILEPATH "NASM compiler" FORCE)
set(ENV{NASM_PATH} "${ENGINE4_NASM_PATH}")

# Perl
set(ENGINE4_PERL_PATH "C:/Dev/Engine4/Vendor/perl/perl/bin/perl.exe")
set(PERL_EXECUTABLE "${ENGINE4_PERL_PATH}" CACHE FILEPATH "Perl executable" FORCE)

# SDL3_image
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

FetchContent_Declare(
    SDL3_image
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_image.git
    GIT_TAG release-3.4.8
    GIT_SHALLOW TRUE
    GIT_SUBMODULES_RECURSE TRUE
)

FetchContent_MakeAvailable(SDL3_image)

# miniz supplies ZIP reading.
FetchContent_Declare(miniz
    GIT_REPOSITORY https://github.com/richgel999/miniz.git
    GIT_TAG 3.1.0
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(miniz)

FetchContent_Declare(
    box2d
    GIT_REPOSITORY https://github.com/erincatto/box2d
    GIT_TAG v3.2.0
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(box2d)

FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui
    GIT_TAG v1.93.0
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(imgui)

#nlohmann json
FetchContent_Declare(
    nlohmannJSON    
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.12.0
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(nlohmannJSON)

add_library(Game STATIC 
    Game/src/Game.cpp
    Game/src/Systems/CollisionSystem.cpp
)

add_library(Engine SHARED
    Engine/src/Engine.cpp
    Engine/src/Renderer.cpp
    Engine/src/TextureSDL.cpp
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

    Engine/src/Camera.cpp

    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_sdlrenderer3.cpp
)

set_target_properties(Engine PROPERTIES
    WINDOWS_EXPORT_ALL_SYMBOLS ON
)

add_library(Log SHARED Log/src/Log.cpp)

add_executable(Engine4Game GameApp/src/Engine4Game.cpp)
add_executable(Engine4Editor EditorApp/src/Engine4Editor.cpp)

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

target_include_directories(Engine PUBLIC
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
)

target_link_libraries(Log PUBLIC spdlog::spdlog)

target_link_libraries(Game PUBLIC 
    Engine
)

target_link_libraries(Game PRIVATE
    nlohmann_json::nlohmann_json
)

target_link_libraries(Engine PUBLIC Log)

target_link_libraries(Engine4Game PRIVATE Game)

target_link_libraries(Engine4Editor PRIVATE Game)

target_link_libraries(Engine PRIVATE
    spdlog::spdlog
    miniz
    nlohmann_json::nlohmann_json
)

target_link_libraries(Engine PUBLIC 
    box2d
    SDL3::SDL3
    SDL3_image::SDL3_image
)

target_compile_definitions(Engine PRIVATE ENGINE_BUILD_DLL )
target_compile_definitions(Log PRIVATE LOG_BUILD_DLL)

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



