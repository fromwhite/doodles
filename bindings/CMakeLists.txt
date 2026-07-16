if(PLATFORM_WEB)
    message("[Web] WebAssembly")

    add_executable(
        doodles_web_ffi
        web_ffi.cpp
        ../src/renderer.cpp
        ../src/buffer.cpp
        ../src/attribute.cpp
    )

    target_include_directories(
        doodles_web_ffi PRIVATE
        ${PROJECT_SOURCE_DIR}/src
    )

    target_compile_options(
        doodles_web_ffi PRIVATE
        "--use-port=emdawnwebgpu"
    )

target_link_options(doodles_web_ffi PRIVATE
    "--use-port=emdawnwebgpu"
    "--bind"
    "-sMODULARIZE=1"
    "-sEXPORT_ES6=1"
    "-sALLOW_MEMORY_GROWTH=0"
    "-sEXPORT_NAME=createDoodlesModule"

)

elseif(APPLE AND NOT APPLE_TARGET_EMBEDDED)

message("[macOS] Native")

elseif(IOS)

    message("[iOS]")

    add_library(
        doodles_ios_ffi
        STATIC
        ios_ffi.mm
        ../src/renderer.cpp
    )

    target_include_directories(
        doodles_ios_ffi PRIVATE
        ${PROJECT_SOURCE_DIR}/externals/dawn/include
        ${PROJECT_BINARY_DIR}/externals/dawn/gen/include
    )

    target_compile_options(
        doodles_ios_ffi PRIVATE
        "-fobjc-arc"
    )

endif()
