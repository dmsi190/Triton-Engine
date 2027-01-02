cmake_minimum_required(VERSION 3.5)

project(Triton)

option(TRITON_ENABLE_ASAN "Enable AddressSanitizer" OFF)
option(TRITON_STATIC_RUNTIME "Enable runtime library static linking" ON)

if(MSVC)
    add_compile_options(
        "$<$<CONFIG:Release>:/O2>"
    )

    if(TRITON_ENABLE_ASAN)
        add_compile_options(
            "$<$<CONFIG:Debug>:/fsanitize=address>"
        )
    endif()

    if(TRITON_STATIC_RUNTIME)
        add_compile_options(
            "$<$<CONFIG:Debug>:/MTd>"
            "$<$<NOT:$<CONFIG:Debug>>:/MT>"
        )
    endif()
endif()

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

set(ALSOFT_ENABLE_MODULES OFF CACHE BOOL "" FORCE)
set(ALSOFT_INSTALL_EXAMPLES OFF CACHE BOOL "" FORCE)
set(ALSOFT_TESTS OFF CACHE BOOL "" FORCE)

set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_SAMPLES OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ASSIMP_TOOLS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ASSIMP_VIEW OFF CACHE BOOL "" FORCE)
set(ASSIMP_INSTALL OFF CACHE BOOL "" FORCE)

set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)

set(OPTION_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(OPTION_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(OPTION_BUILD_GPU_TESTS OFF CACHE BOOL "" FORCE)
set(OPTION_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(OPTION_BUILD_TOOLS OFF CACHE BOOL "" FORCE)
set(OPTION_BUILD_CHECK OFF CACHE BOOL "" FORCE)

set(JPH_USE_VK OFF CACHE BOOL "" FORCE)
set(JPH_BUILD_SAMPLES OFF CACHE BOOL "" FORCE)

set(TRACY_ENABLE ON CACHE BOOL "" FORCE)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(TRACY_ENABLE ON CACHE BOOL "" FORCE)
else()
    set(TRACY_ENABLE OFF CACHE BOOL "" FORCE)
endif()

add_subdirectory(thirdparty/assimp)
add_subdirectory(thirdparty/freetype)
add_subdirectory(thirdparty/openal-soft)
add_subdirectory(thirdparty/sdl)
add_subdirectory(thirdparty/glbinding)
add_subdirectory(thirdparty/jolt-physics/Build)
add_subdirectory(thirdparty/tracy)
add_subdirectory(thirdparty/stb_lib)
add_subdirectory(thirdparty/tinyddsloader_lib)

#add_subdirectory(tools)
add_subdirectory(engine)
#add_subdirectory(editor)
add_subdirectory(examples)

if(MSVC)
    if(TARGET assimp)
        target_compile_options(assimp PRIVATE /WX-)
    endif()

    if(TARGET TritonEngine)
    #   target_compile_options(TritonEngine PRIVATE /W4 /WX)
    endif()
endif()