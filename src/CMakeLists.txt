add_executable(doodles main.cpp renderer.cpp buffer.cpp attribute.cpp)

if(NOT PLATFORM_WEB AND NOT APPLE_TARGET_EMBEDDED)
    target_include_directories(doodles PRIVATE
        ${PROJECT_SOURCE_DIR}/externals/dawn/include
        ${PROJECT_BINARY_DIR}/externals/dawn/gen/include
        ${PROJECT_SOURCE_DIR}/externals/dawn/third_party/glfw/include
    )
    target_link_directories(doodles PRIVATE
        ${PROJECT_BINARY_DIR}/externals/dawn/src/dawn/native
        ${PROJECT_BINARY_DIR}/externals/dawn/src/dawn
        ${PROJECT_BINARY_DIR}/externals/dawn/third_party/glfw/src
    )
    target_link_libraries(doodles PRIVATE
        dawn_native dawn_proc glfw
        "-framework Cocoa" "-framework Metal" "-framework QuartzCore" "-framework IOKit"
    )
endif()
