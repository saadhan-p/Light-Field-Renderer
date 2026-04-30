# Light Field Renderer

An interactive OpenGL-based light field viewer built in modern C++.

This project renders a pre-captured `10 x 10` grid of images as a lightweight light-field experience. Instead of switching between images abruptly, the renderer loads the entire dataset into a `GL_TEXTURE_2D_ARRAY` and blends neighboring views in the fragment shader. The result is a smooth parallax-like effect controlled in real time by mouse movement.

## Why This Project Is Interesting

This is a compact graphics project that demonstrates several useful real-time rendering ideas in a clean, understandable form:

- Light field view synthesis from a discrete image grid
- GPU-side interpolation between neighboring captures
- Texture-array based data organization in OpenGL
- Full-screen quad rendering with a shader-driven image pipeline
- Real-time input mapping from screen-space mouse motion to virtual camera motion

It is a strong portfolio piece for graphics programming because it connects image-based rendering concepts with practical OpenGL implementation.

## What It Does

The application:

- opens a GLFW window and initializes an OpenGL 3.3 core context
- loads `100` images from `data/1.png` through `data/100.png`
- stores them as layers inside a single 2D texture array
- tracks the mouse as a normalized virtual camera position
- finds the four nearest views around that position
- bilinearly blends those four views in the fragment shader
- renders the final synthesized frame to a full-screen quad

The included dataset contains `100` PNG images at `768 x 1024`, arranged as a `10 x 10` view grid.

## Render Pipeline

The runtime flow is straightforward:

1. `src/main.cpp` creates the window, compiles shaders, and loads the light-field dataset.
2. `src/texture.cpp` allocates a `GL_TEXTURE_2D_ARRAY` and uploads each numbered image as one layer.
3. The mouse position is normalized into a `[0, 1]` camera coordinate.
4. `shaders/lightfield.frag` maps that coordinate into grid space.
5. The shader samples the four closest views and blends them using bilinear interpolation.
6. The synthesized result is drawn to the screen through a full-screen quad.

## Project Structure

```text
light/
├── CMakeLists.txt          # Build configuration
├── data/                   # 100 captured light-field views
├── shaders/
│   ├── lightfield.vert     # Pass-through vertex shader
│   └── lightfield.frag     # View selection + interpolation shader
├── src/
│   ├── main.cpp            # App setup, render loop, input mapping
│   ├── shader.h/.cpp       # Shader compilation and uniform helpers
│   ├── texture.h/.cpp      # Texture-array loading logic
│   └── Camera.h            # Present in repo, not currently used by main flow
└── vendor/                 # Bundled third-party dependencies
```

## Tech Stack

- C++17
- OpenGL 3.3 Core
- GLFW
- GLAD
- GLM
- stb_image
- CMake

## Controls

- Move mouse: shift the virtual viewpoint across the light-field grid
- `Esc`: close the application

## Build Instructions

### Requirements

- CMake `3.10+`
- A C++17-compatible compiler
- OpenGL 3.3 support
- GLFW installed on your system

### macOS

The current `CMakeLists.txt` is set up primarily for macOS and links:

- `Cocoa`
- `OpenGL`
- `IOKit`
- `CoreFoundation`

It also expects `glfw3` to be discoverable through CMake, which commonly works if GLFW was installed with Homebrew.

```bash
brew install glfw
mkdir -p build
cd build
cmake ..
cmake --build .
./LightFieldRenderer
```

## Dataset Expectations

The program currently assumes:

- images are stored in `data/`
- filenames follow the exact pattern `1.png`, `2.png`, ..., `100.png`
- the grid is `10 x 10`
- all images share the same dimensions and channel layout

If you replace the dataset, keep those assumptions in sync with the constants in `src/main.cpp`.

## Implementation Notes

- The renderer uses a full-screen quad instead of scene geometry, which keeps the pipeline focused on image-based rendering.
- Mouse coordinates are normalized to a virtual camera range of `[0, 1]`.
- The fragment shader converts that normalized position into grid coordinates and blends the nearest four captures.
- The texture loader allocates `totalImages + 1` layers and uploads images starting at layer `1`, so indexing is intentionally aligned with filenames.

## Current Limitations

- The grid size is hardcoded to `10 x 10`.
- The data path is hardcoded to `data/`.
- The build configuration is currently macOS-oriented.
- There is minimal runtime validation for inconsistent image dimensions or missing files.
- `src/Camera.h` exists in the repository but is not part of the active rendering path.

## Ideas For Next Improvements

- make the grid size and dataset path configurable
- support different image naming schemes
- add runtime validation for mismatched resolutions or channels
- add keyboard controls for depth, focus, or sensitivity
- support Linux and Windows build targets in CMake
- add an on-screen HUD for dataset info and camera coordinates
- record a short demo GIF for the GitHub landing page

## Why It Works Well As A Portfolio Project

This repository communicates more than just “I can open a window and draw a texture.” It shows:

- understanding of GPU data layout
- familiarity with shader-based image synthesis
- practical OpenGL resource management
- real-time interaction design
- a clear bridge between computational imaging concepts and graphics implementation

If you are showcasing graphics, vision, or rendering work, this project makes a strong impression because the idea is advanced while the code remains compact and readable.

## License

No license file is currently included in this repository. If you plan to publish it publicly on GitHub, adding a license is recommended.
