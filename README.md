<p align="center">
  <img src=".github/brand/banner.png" alt="OpenSandbox" width="830">
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-20-feb168?style=flat-square&logo=cplusplus&logoColor=ffffff&labelColor=5486a4" alt="C++20">
  <img src="https://img.shields.io/badge/OpenGL-4.6-feb168?style=flat-square&logo=opengl&logoColor=ffffff&labelColor=5486a4" alt="OpenGL 4.6">
  <img src="https://img.shields.io/badge/platform-Windows-feb168?style=flat-square&labelColor=5486a4" alt="Windows">
  <img src="https://img.shields.io/badge/licence-MIT-feb168?style=flat-square&labelColor=5486a4" alt="MIT licence">
</p>

<p align="center">
  <a href="#features">Features</a> |
  <a href="#experiments">Experiments</a> |
  <a href="#architecture">Architecture</a> |
  <a href="#dependencies">Dependencies</a> |
  <a href="#download">Download</a> |
  <a href="#building-from-sources">Building From Sources</a>
</p>

OpenSandbox is a personal OpenGL wrapper and framework, built to learn and experiment with modern OpenGL.

<p align="center">
  <img src=".github/screenshots/deferred.png" alt="OpenSandbox running the Deferred experiment: coloured point lights over a field of cubes, with the sandbox and profiler panels">
</p>

## Features
- Modern OpenGL 4.6 wrapped API using Direct State Access
- A single sandbox application with experiments that can be switched while running
- Shaders hot reload
- UI controls generated from the shader uniforms
- CPU and GPU profilers with nested scopes and calls per frame
- Fixed time step update
- ImGui integration
- Pipeline state with state caching
- Vertex, index, uniform and shader storage buffers, plus a generic buffer
- Persistent mapped buffers
- Framebuffers with multiple render targets
- Compute shaders
- Tessellation and geometry shaders
- Multi draw indirect
- Timer and timestamp queries
- Debug groups and object labels

## Experiments
The `Sandbox` application runs one experiment at a time, selected from its panel. Each experiment showcases one OpenGL feature.

Their shaders can be edited while the application is running: they are recompiled when saved, and every uniform that is not set by the code gets a control in the panel.

| Experiment | Showcases |
|---|---|
| `Triangle` | Buffers, vertex array, uniforms and shaders hot reload |
| `Compute` | Compute shader writing into a texture |
| `Shadows` | Shadow mapping with polygon offset clamp |
| `Deferred` | Deferred shading with multiple render targets |
| `DeferredReconstruction` | Deferred shading with the position rebuilt from the depth buffer |
| `Tessellation` | Tessellation shaders with distance based level of detail |
| `IndirectDraw` | GPU culling in a compute shader and multi draw indirect count |
| `Particles` | Particles simulated in a compute shader and drawn from a shader storage buffer |

<p align="center">
  <img src=".github/screenshots/shadows.png" alt="Shadows experiment" width="410">
  <img src=".github/screenshots/indirectdraw.png" alt="IndirectDraw experiment" width="410">
</p>

<p align="center">
  <img src=".github/screenshots/tessellation.png" alt="Tessellation experiment" width="410">
  <img src=".github/screenshots/compute.png" alt="Compute experiment" width="410">
</p>

<p align="center">
  <img src=".github/screenshots/particles.png" alt="Particles experiment" width="410">
  <img src=".github/screenshots/triangle.png" alt="Triangle experiment" width="410">
</p>

## Architecture
OpenSandbox is divided into 2 libraries and 1 application. `OpenSandboxGL` can be used without the framework.

### OpenSandboxGL
The OpenGL wrapper. It only depends on glad and GLM.

| Module | Role |
|---|---|
| `Debug` | Logging and assertions |
| `Settings` | Enumerations of the OpenGL settings |
| `Data` | Descriptors, pipeline state and results |
| `Context` | OpenGL driver |
| `Buffers` | Buffers, vertex array, framebuffer and renderbuffer |
| `Resources` | Textures, shader stages and shader programs |
| `Queries` | Timer and timestamp queries |

### OpenSandbox
The framework, built on top of `OpenSandboxGL`.

| Module | Role |
|---|---|
| `Windowing` | Windowing, built around [GLFW](https://github.com/glfw/glfw) |
| `UI` | UI, panels and uniform editor, built around [ImGui](https://github.com/ocornut/imgui) |
| `Core` | Application, sandbox and experiments |
| `Resources` | Shaders with hot reload, meshes and primitives |
| `Geometry` | Vertex |
| `Entities` | Camera |
| `Profiling` | CPU and GPU profilers |
| `Time` | Clock |

### Sandbox
The application, with one class per experiment.

## Dependencies
| Library | Use |
|---|---|
| [glad](https://github.com/Dav1dde/glad) | OpenGL functions loader |
| [GLFW](https://github.com/glfw/glfw) 3.4 | Windowing and inputs |
| [GLM](https://github.com/g-truc/glm) 1.0.1 | Mathematics |
| [ImGui](https://github.com/ocornut/imgui) 1.91.9 | GUI |
| [CMake](https://cmake.org/) | Project generation |

## Download
The OpenGL wrapper is available prebuilt in the [releases](https://github.com/maxbrundev/OpenSandbox/releases), with its headers and its static libraries in Debug and Release.

## Requirements
- Windows 10 or newer
- Visual Studio 2022 or newer
- CMake 3.20 or newer
- GPU supporting OpenGL 4.6

## Building From Sources
```powershell
git clone https://github.com/maxbrundev/OpenSandbox
cd OpenSandbox
.\Scripts\GenerateVisualStudioProject.bat # Generate project files for Visual Studio 2026
.\build\OpenSandbox.slnx # Open the solution in Visual Studio
```

OpenSandbox uses CMake to generate project files. To generate them, execute `GenerateVisualStudioProject.bat` located in the `Scripts` folder. By default, `GenerateVisualStudioProject.bat` generates project files for Visual Studio 2026 in the `build` folder. If you want to use Visual Studio 2022, you can execute it from the command line with an argument (e.g. `.\Scripts\GenerateVisualStudioProject.bat 2022`).

To build the OpenGL wrapper only, without the framework and its dependencies, generate with `-DOPENSANDBOX_BUILD_FRAMEWORK=OFF`.

## Licence
OpenSandbox is licenced under an MIT Licence.
