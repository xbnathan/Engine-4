cmake_minimum_required(VERSION 3.25)

project(NeoGrengine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

file(GLOB_RECURSE NEO_RESOURCE_FILES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Resources/*")
set(NEO_RESOURCE_ZIP "${CMAKE_CURRENT_BINARY_DIR}/Resources.zip")
add_custom_command(OUTPUT "${NEO_RESOURCE_ZIP}"
    COMMAND ${CMAKE_COMMAND} -E tar cf "${NEO_RESOURCE_ZIP}" --format=zip -- Resources
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    DEPENDS ${NEO_RESOURCE_FILES}
    VERBATIM
)
add_custom_target(NeoResources DEPENDS "${NEO_RESOURCE_ZIP}")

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

set(SDLIMAGE_AVIF OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_JPG ON CACHE BOOL "" FORCE)
set(SDLIMAGE_WEBP OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_TIF OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_JXL OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_PNG ON CACHE BOOL "" FORCE)
set(SDLIMAGE_BACKEND_STB ON CACHE BOOL "" FORCE)
set(SDLIMAGE_VENDORED OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_AVIF OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    SDL3_image
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_image.git
    GIT_TAG release-3.4.8
    GIT_SHALLOW TRUE
    GIT_SUBMODULES ""
)

FetchContent_MakeAvailable(SDL3_image)

# miniz supplies ZIP reading.
FetchContent_Declare(miniz
    GIT_REPOSITORY https://github.com/richgel999/miniz.git
    GIT_TAG 3.1.0
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(miniz)

add_library(Game STATIC 
    Game/src/Game.cpp
    Game/Systems/CollisionSystem.cpp
)

add_library(Engine SHARED
    Engine/src/Engine.cpp
    Engine/src/Renderer.cpp
    Engine/src/TextureSDL.cpp
    Engine/include/Neo/Component.h
    Engine/include/Neo/GameObject.h
    Engine/include/Neo/Transform.h
    Engine/src/Input.cpp

    Engine/src/ResourceManager.cpp
    Engine/src/DFS.cpp
    Engine/src/ZFS.cpp
    Engine/src/VFS.cpp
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

target_link_libraries(Engine PRIVATE SDL3::SDL3 SDL3_image::SDL3_image miniz)

target_compile_definitions(Engine PRIVATE ENGINE_BUILD_DLL )

foreach(app_target IN ITEMS NeoGame NeoEditor)
    add_custom_target(${app_target}Resources
        COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:${app_target}>"
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/Resources" "$<TARGET_FILE_DIR:${app_target}>/Resources"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${NEO_RESOURCE_ZIP}" "$<TARGET_FILE_DIR:${app_target}>/Resources.zip"
        DEPENDS NeoResources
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



