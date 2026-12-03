# Inspecta

**Inspecta** is a windows OBJ 3D model viewer built with C++ and Vulkan. It provides a real-time rendering environment for loading and inspecting 3D models, with support for textured materials (via MTL), lighting, and interactive camera controls.

The project is built around Vulkan's RAII interface and follows a modular architecture to separate window management, rendering resources, device management, and application logic.

![inspecta](./docs/images/inspecta.png)

## Features

- **3D Model Loading** - Load 3D models from external files, including their geometry and material information.
- **Vulkan Rendering** - Real-time rendering using the Vulkan graphics API.
- **Texture Mapping** - Support for diffuse textures and texture sampling.
- **Material Properties** - Support for diffuse color, specular color, and shininess.
- **Lighting** – Configurable directional lighting and ambient lighting.
- **Interactive Camera** - Orbit (left click), pan (right click), and zoom controls (mouse wheel) for inspecting models (WASD to move, space to go up, left-ctrl to go down and R to reset the camera).
- **Depth Buffering** - Depth testing for correct 3D geometry rendering.
- **Multisampling** - Support for multisample anti-aliasing (MSAA).
- **Frame Synchronization** - Vulkan semaphores and fences for managing multiple frames in flight.
- **Swapchain Recreation** - Handles window resizing and swapchain-dependent resource recreation.

## Technologies

| Technology | Purpose |
| --- | --- |
| C++ | Main programming language |
| Vulkan | Graphics API |
| Vulkan-Hpp RAII | Vulkan resource management |
| GLFW | Window creation and input handling |
| GLM | Mathematics and transformations |
| CMake | Build system |

## Requirements

- C++ compiler with C++20 support
- CMake
- Vulkan SDK
- GLFW
- GLM
- A GPU with Vulkan support

Make sure the Vulkan SDK is installed and properly configured on your system.

## Building

Clone the repository:

bash

```bash
git clone https://github.com/YOUR_USERNAME/inspecta.git
cd inspecta
```

Configure the project:

bash

```bash
cmake --preset windows-release
```

Build the project:

bash

```bash
cmake --build build --config windows-release
```

Run the executable (From the project root. Else, the relative path to the shaders won't work.):

bash

```bash
./build/Release/inspecta.exe
```

## Architecture

Inspecta is organized into several components:

- **Application** – Coordinates initialization, the main loop, frame rendering, and resource management.
- **Window** – Handles GLFW window creation, events, and user input.
- **Core** – Manages Vulkan instance creation, physical and logical devices, and presentation surfaces.
- **Renderer** – Contains the rendering resources, including buffers, textures, descriptors, graphics pipeline, depth resources, and swapchain.
- **Camera** – Handles interactive camera movement and view transformations.
- **Model** – Loads and manages mesh geometry and material information.

Vulkan resources are managed using RAII wrappers to ensure automatic resource cleanup and reduce manual lifetime management.

## Documentation

The source code uses Doxygen-style documentation comments.

Documentation can be generated using [Doxygen](<https://www.doxygen.nl/>) by configuring a `Doxyfile` for the project.

## License

- Code: MIT License.
- Assets: "Viking Room" [(link)](https://sketchfab.com/3d-models/viking-room-a49f1b8e4f5c4ecf9e1fe7d81915ad38) (unmodified) by **nigelgoh**, distributed under CC-BY 4.0.
