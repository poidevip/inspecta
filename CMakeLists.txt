cmake_minimum_required(VERSION 3.25)

project(inspecta
    VERSION 1.0.0
    DESCRIPTION "A Vulkan rendering application"
    LANGUAGES CXX
)

# --------------------------------------------------
# C++ configuration
# --------------------------------------------------

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --------------------------------------------------
# Dependencies
# --------------------------------------------------

find_package(Vulkan REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(tinyobjloader CONFIG REQUIRED)

find_path(STB_INCLUDE_DIR
    NAMES stb_image.h
    REQUIRED
)

# --------------------------------------------------
# Slang compiler
# --------------------------------------------------

find_program(SLANGC_EXECUTABLE
    NAMES slangc slangc.exe
    HINTS
        "$ENV{VULKAN_SDK}/Bin"
        "$ENV{VULKAN_SDK}/bin"
    REQUIRED
)

message(STATUS "Slang compiler: ${SLANGC_EXECUTABLE}")

# --------------------------------------------------
# Shader compilation
# --------------------------------------------------

set(SHADER_SOURCE
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders/inspecta.slang"
)

set(SHADER_OUTPUT_DIR
    "${CMAKE_CURRENT_BINARY_DIR}/shaders"
)

set(SHADER_OUTPUT
    "${SHADER_OUTPUT_DIR}/inspecta.spv"
)

add_custom_command(
    OUTPUT "${SHADER_OUTPUT}"

    COMMAND ${CMAKE_COMMAND} -E make_directory
        "${SHADER_OUTPUT_DIR}"

    COMMAND "${SLANGC_EXECUTABLE}"
        "${SHADER_SOURCE}"
        -target spirv
        -profile spirv_1_5
        -entry vertMain
        -entry fragMain
        -o "${SHADER_OUTPUT}"

    DEPENDS "${SHADER_SOURCE}"

    COMMENT "Compiling Slang shaders"
    VERBATIM
)

add_custom_target(inspecta_shaders
    DEPENDS "${SHADER_OUTPUT}"
)

# --------------------------------------------------
# Executable
# --------------------------------------------------


add_executable(inspecta
    src/main.cpp
    src/application.cpp
    src/window.cpp

    src/core/instance.cpp
    src/core/surface.cpp
    src/core/physical_device.cpp
    src/core/logical_device.cpp

    src/renderer/swapchain.cpp
    src/renderer/depth_resources.cpp
    src/renderer/graphics_pipeline.cpp
    src/renderer/buffer.cpp
    src/renderer/vertex_buffer.cpp
    src/renderer/index_buffer.cpp
    src/renderer/command_resources.cpp
    src/renderer/model.cpp
    src/renderer/texture.cpp
    src/renderer/model.cpp
    src/renderer/texture.cpp
    src/renderer/uniform_buffer.cpp
    src/renderer/descriptor_resources.cpp
    src/renderer/camera.cpp
)

target_compile_definitions(inspecta PRIVATE
    VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
)


add_dependencies(inspecta inspecta_shaders)

target_include_directories(inspecta
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
        "${STB_INCLUDE_DIR}"
)

target_link_libraries(inspecta
    PUBLIC
        Vulkan::Vulkan
        glfw
        glm::glm
        tinyobjloader::tinyobjloader
)



# --------------------------------------------------
# Runtime assets
# --------------------------------------------------

file(COPY
    "${CMAKE_CURRENT_SOURCE_DIR}/models"
    "${CMAKE_CURRENT_SOURCE_DIR}/textures"
    DESTINATION "${CMAKE_CURRENT_BINARY_DIR}"
)

# --------------------------------------------------
# Visual Studio debugging
# --------------------------------------------------

set_property(TARGET inspecta PROPERTY
    VS_DEBUGGER_WORKING_DIRECTORY
    "${CMAKE_CURRENT_BINARY_DIR}"
)
