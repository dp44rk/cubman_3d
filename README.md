# Cubeman 3D - Swimming Animation

A 3D skeletal animation application built with OpenGL, featuring a cubeman character performing swimming animations (freestyle and backstroke).

## Overview

This project demonstrates a 3D skeletal animation system using OpenGL 3.3. The application renders a cubeman character with a hierarchical skeleton structure and animates it with keyframe-based swimming motions.

## Features

- **3D Skeletal Animation System**: Hierarchical bone structure with keyframe interpolation
- **Swimming Animations**: 
  - Freestyle swimming animation
  - Backstroke swimming animation
- **Camera Controls**: Multiple camera presets and interactive controls
- **OpenGL Rendering**: Modern OpenGL 3.3 Core Profile rendering pipeline
- **Shader System**: Custom vertex and fragment shaders

## Project Structure

### Core Components

- **`main.cpp`**: Main application entry point, window management, and animation loop
- **`Cubeman.h/cpp`**: Cubeman character structure builder
- **`Skeleton.h/cpp`**: Skeleton hierarchy and bone management
- **`Node.h/cpp`**: Individual bone/node representation with transform hierarchy
- **`Animator.h/cpp`**: Keyframe animation system with interpolation
- **`Keyframe.h/cpp`**: Animation keyframe data structure
- **`Pose.h/cpp`**: Pose representation for animation states
- **`Interpolator.h/cpp`**: Interpolation utilities for smooth animation
- **`Camera.h/cpp`**: Camera system with perspective/orthographic projection
- **`CameraController.h`**: Camera control utilities
- **`Shader.h/cpp`**: OpenGL shader program management
- **`Cube.h/cpp`**: Basic cube mesh for rendering
- **`Mesh.h/cpp`**: Mesh data structure

### Shaders

- **`basic.vert`**: Vertex shader for 3D transformation
- **`basic.frag`**: Fragment shader for rendering

### Dependencies

- **GLFW**: Window and input management
- **GLAD**: OpenGL function loader
- **GLM**: OpenGL Mathematics library for vectors and matrices

### Build Files

- **`Teat1.vcxproj`**: Visual Studio project file
- **`Debug/`**: Build output directory with compiled objects

## Controls

### Camera Presets
- **`1`**: Side view
- **`2`**: Over-the-shoulder view (default)
- **`3`**: Front view

### Camera Movement
- **`W`**: Move up/forward (depending on camera mode)
- **`S`**: Move down/backward (depending on camera mode)
- **`A`**: Move left
- **`D`**: Move right

### Zoom
- **`+` (Equal key)**: Zoom in
- **`-` (Minus key)**: Zoom out

### Other
- **`ESC`**: Exit application

## Animation System

The animation system uses keyframe-based interpolation:

- **Keyframes**: Defined at specific time points (0.0, 0.33, 0.66, 1.0 seconds)
- **Pose**: Contains rotation data for each bone
- **Interpolation**: Smooth transitions between keyframes
- **Duration**: 1.0 second per animation cycle

### Supported Bones

- `Body`: Main torso
- `R_Arm` / `L_Arm`: Right/Left upper arms
- `R_Forearm` / `L_Forearm`: Right/Left forearms
- `R_UpperLeg` / `L_UpperLeg`: Right/Left upper legs
- `R_LowerLeg` / `L_LowerLeg`: Right/Left lower legs

## Building

### Requirements

- C++ compiler with C++17 support
- OpenGL 3.3 or higher
- CMake (optional) or Visual Studio

### Visual Studio

1. Open `Teat1.vcxproj` in Visual Studio
2. Configure include paths for:
   - `include/GLFW/`
   - `include/glad/`
   - `include/glm/`
3. Add `src/glad.c` to the project
4. Build the project

### Manual Compilation

```bash
# Compile GLAD loader
gcc -c src/glad.c -o glad.o -Iinclude

# Compile main application
g++ -std=c++17 *.cpp glad.o -lglfw -lGL -o cubeman_swimming

# Run
./cubeman_swimming
```

## Technical Details

- **OpenGL Version**: 3.3 Core Profile
- **Window Size**: 800x600 (default)
- **Animation Loop**: Real-time with delta time calculation
- **Rendering**: Depth testing enabled, custom clear color

## License

This project appears to be a learning/educational project for 3D graphics and animation.

