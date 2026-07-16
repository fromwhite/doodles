cmake_minimum_required(VERSION 3.19)

project(doodles LANGUAGES CXX OBJCXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ========================================================
# Dawn
# ========================================================
set(DAWN_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(DAWN_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(TINT_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(DAWN_USE_X11 OFF CACHE BOOL "" FORCE)

set(DAWN_ENABLE_D3D11 OFF CACHE BOOL "" FORCE)
set(DAWN_ENABLE_D3D12 OFF CACHE BOOL "" FORCE)
set(DAWN_ENABLE_VULKAN OFF CACHE BOOL "" FORCE)
set(DAWN_ENABLE_METAL OFF CACHE BOOL "" FORCE)
set(DAWN_ENABLE_DESKTOP_GL OFF CACHE BOOL "" FORCE)
set(DAWN_ENABLE_OPENGLES OFF CACHE BOOL "" FORCE)

if(APPLE)
    set(DAWN_ENABLE_METAL ON CACHE BOOL "" FORCE)
    message(STATUS "Apple ：Metal ON")
elseif(WIN32)
    set(DAWN_ENABLE_D3D12 ON CACHE BOOL "" FORCE)
    set(DAWN_ENABLE_VULKAN ON CACHE BOOL "" FORCE)
    message(STATUS "Windows ：D3D12 & Vulkan ON")
elseif(LINUX)
    set(DAWN_ENABLE_VULKAN ON CACHE BOOL "" FORCE)
    message(STATUS "Linux ：Vulkan ON")
endif()

# ========================================================
# EXTERNALS
# ========================================================
option(PLATFORM_WEB "Build for WebAssembly using Emscripten" OFF)

if(PLATFORM_WEB)
    message(STATUS "[Web] WebAssembly ...")
    add_subdirectory(bindings)
else()
    message(STATUS "[Native] iOS ...")

    if(NOT IOS)
        set(DAWN_FETCH_DEPENDENCIES ON CACHE BOOL "Fetch Dawn dependencies" FORCE)

        add_subdirectory(externals/dawn)

        option(BUILD_EXTERNALS "Build the doodles externals" OFF)

        if(BUILD_EXTERNALS)
            message(STATUS "EXTERNALS ON")
        else()
            add_subdirectory(src)
        endif()
    endif()

    add_subdirectory(bindings)
endif()
