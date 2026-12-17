# Pip-Girl Terminal — Computer Graphics Project

## 1. Project Overview

Pip-Girl Terminal is a computer graphics project inspired by the wearable Pip-Boy interface from the Fallout series.

The project explores three-dimensional modeling and two different rendering approaches: CPU-based ray tracing and GPU-based rasterization. The 3D model was created in Blender and exported as an OBJ file for use by both rendering programs.

The goal is to demonstrate how the same geometric model can be loaded, processed, and displayed using different computer graphics techniques.

## 2. Project Structure

```text
PipGirlTrial/
├── README.md
├── Makefile
├── Mesh.h
├── OBJLoader.h
├── OBJLoader.cpp
├── terminal_ray.cpp
├── terminal_ray_backup.cpp
├── terminal_raster.cpp
├── terminal_ray.ppm
├── models/
│   ├── PipGirlTerminal2.obj
│   └── PipGirlTerminal2.mtl
└── shaders/
    ├── vertex.glsl
    └── fragment.glsl
```

## 3. Technologies

- Blender — 3D modeling and OBJ export
- C++ — rendering programs and geometry processing
- OpenGL — GPU rendering
- GLFW — window and input management
- GLAD — OpenGL function loading
- GLSL — vertex and fragment shaders
- OBJ/MTL — 3D geometry and material assignments
- Make — build automation

The GPU rasterizer uses the course-provided GLFW/GLAD dependency folder located at `../glfw-base/`.

## 4. 3D Model and OBJ Loader

The Pip-Girl model was created in Blender and exported to OBJ format.

The model contains:
- 12,922 vertices
- 21,769 triangles
- Five material groups

The custom OBJ loader processes vertex positions, texture coordinates, normals, material assignments, and face definitions. Polygon faces are triangulated so they can be rendered as triangles.

The material groups include the cuff cushion, charcoal housing, screen-related components, and text.

The OBJ and MTL files provide geometry and material assignments. They do not automatically reproduce every Blender shader, texture, or animation.

## 5. CPU Ray Tracer

`terminal_ray.cpp` implements a CPU-based ray tracer.

Implemented techniques include:
- Ray generation from a camera viewpoint
- Triangle intersection using the Möller–Trumbore algorithm
- Bounding-sphere intersection as an optimization
- Vector operations, including dot products, cross products, and normalization
- Material-based color assignment
- Ambient and diffuse lighting
- PPM image output

The program loads the exported Pip-Girl OBJ model, processes its triangles, and generates `terminal_ray.ppm`.

The current implementation demonstrates triangle-based ray tracing and lighting. It does not implement a complete reflection or cast-shadow system.

## 6. GPU Rasterizer

`terminal_raster.cpp` implements a GPU-based rasterizer using OpenGL.

Implemented techniques include:
- GLFW window creation
- GLAD OpenGL function loading
- OBJ model loading
- Triangle grouping by material
- Vertex Array Objects (VAOs)
- Vertex Buffer Objects (VBOs)
- Vertex and fragment shader programs
- Model, view, and projection transformations
- Perspective projection
- Depth testing
- GPU triangle rendering using `glDrawArrays`

The vertex shader applies the transformation matrices, while the fragment shader outputs the assigned material color.

The current rasterizer uses flat material colors rather than reproducing the full Blender material and texture appearance.

## 7. Building the Project

Run the following commands from the `PipGirlTrial` directory.

Build both programs:

```bash
make
```

Force a complete rebuild:

```bash
make -B
```

Run the CPU ray tracer:

```bash
./terminal_ray
```

Run the GPU rasterizer:

```bash
./terminal_raster
```

Close the rasterizer window by pressing ESC.

Remove generated executables and the PPM image:

```bash
make clean
```

The GPU build requires the course-provided GLFW/GLAD dependencies in the sibling `glfw-base` directory.

## 8. Current Implementation Summary

| Component | Implementation |
|---|---|
| Blender model | Exported 3D OBJ model |
| OBJ loader | Geometry and material parsing |
| CPU ray tracer | Triangle intersections and diffuse lighting |
| GPU rasterizer | OpenGL triangle rendering |
| Vertex shader | Model, view, and projection transformations |
| Fragment shader | Material color output |
| Image output | PPM ray-traced image |

## 9. Computer Graphics Concepts Demonstrated

This project applies several concepts from computer graphics:

- Three-dimensional geometry and mesh representation
- Coordinate systems and transformations
- Vector mathematics
- Camera positioning and perspective projection
- Ray-triangle intersection
- Surface material assignment
- Lighting calculations
- GPU rendering pipelines
- Vertex and fragment shader programming

The project demonstrates two approaches to rendering the same 3D model: calculating ray intersections on the CPU and processing triangles through the GPU rasterization pipeline.