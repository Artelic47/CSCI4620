# Pip-Girl Terminal — Computer Graphics Project

## 1. Project Overview

Pip-Girl Terminal is a computer graphics project inspired by the visual design of the Pip-Boy interface from the Fallout series.

The project explores how a single graphical concept can be represented through different graphics techniques. The current prototype includes a 2D OpenGL rasterized interface and a CPU-based ray-traced 3D terminal scene, alongside plans for a more detailed Blender model.

The goal is to develop a more complete 3D Pip-Girl model and use it to explore the differences between modeling, rasterization, and ray tracing.

This project builds on concepts and programming techniques developed throughout the semester, including previous Pac-Man, OBJ parsing, and Minecraft-style torch ray-tracing assignments.

## 2. Project Structure

```text
PipGirlTrial/
│
├── README.md
├── terminal_raster.cpp
├── terminal_ray.cpp
│
├── terminal_raster       # Compiled executable
├── terminal_ray          # Compiled executable
└── terminal_ray.ppm      # Generated ray-traced image
```

The compiled executables and generated image are outputs rather than source files. Blender project and OBJ files should be added to this directory when ready for submission.

## 3. Technologies and Graphics Concepts

| Technology | Purpose |
|---|---|
| Blender | 3D modeling, materials, shading, and rendering |
| C++ | Graphics programming and mathematical operations |
| OpenGL | GPU-based rasterization |
| GLUT | Window creation and application callbacks |
| CPU Ray Tracing | Ray generation, geometric intersections, and lighting |
| OBJ | 3D model exchange format planned for renderer integration |

### Graphics Concepts

- **Modeling:** Constructing 3D objects using geometric primitives and mesh geometry.
- **Coordinate Systems:** Representing object positions and camera directions in 2D and 3D space.
- **Vector Mathematics:** Using vector addition, subtraction, normalization, dot products, and cross products.
- **Rasterization:** Converting geometric primitives into pixels for display.
- **Ray Tracing:** Casting rays through an image plane to calculate intersections with scene geometry.
- **Lighting:** Using surface normals, ambient illumination, and diffuse lighting to calculate surface brightness.
- **Projection:** Transforming coordinates into a view suitable for rendering.

## 4. Implementation

### 4.1 OpenGL Rasterization — `terminal_raster.cpp`

The rasterization program creates a 2D front-facing terminal interface using C++, OpenGL, and GLUT.

The scene includes:
- A dark background.
- A gray terminal body.
- A black screen border.
- A green terminal display.
- Status messages and interface text.
- Three physical-style buttons.

The program uses OpenGL drawing primitives and vertex coordinates to construct the interface.

**Implementation details:**
- `rectangle()` submits four vertices to create a quadrilateral.
- `drawText()` displays text using GLUT bitmap fonts.
- `display()` draws the terminal components.
- `reshape()` updates the viewport and orthographic projection.
- `glutSwapBuffers()` displays the completed frame using double buffering.

The current implementation uses OpenGL's immediate-mode fixed-function pipeline. Custom programmable vertex and fragment shaders and 3D OBJ rendering remain future development goals.

### 4.2 CPU Ray Tracing — `terminal_ray.cpp`

The ray tracer generates a 3D terminal scene and writes the rendered result to a PPM image.

Unlike rasterization, which processes geometric primitives for display, this program traces camera rays through individual image pixels and calculates their intersections with scene geometry.

**Implementation details:**

1. **Vector mathematics:** A custom `Vec` structure represents 3D coordinates and supports vector operations.
2. **Camera setup:** Forward, right, and up vectors establish the camera coordinate system.
3. **Ray generation:** Each image pixel receives a corresponding camera ray.
4. **Geometric intersections:** The program uses the slab method to test rays against axis-aligned bounding boxes (AABBs).
5. **Surface normals:** Intersection calculations identify the surface orientation.
6. **Lighting:** Ambient and diffuse illumination determine the final surface color.
7. **Image output:** Pixel colors are written to a PPM image.

The current scene contains two box-based objects: the main terminal body and its green display.

**Current limitations:** The prototype does not yet implement arbitrary triangle intersections, reflections, cast shadows, or Blender OBJ parsing.

## 5. Blender Modeling and Rendering

Blender is intended to provide the primary 3D model for the final Pip-Girl project.

The Blender portion will be used to explore:

- Object Mode and Edit Mode modeling.
- Mesh geometry and object transformations.
- Material creation and texture mapping.
- Shader-based surface appearance.
- EEVEE rasterized rendering.
- Cycles ray-traced rendering.
- Rigid-body animation.
- Armatures and soft-body deformation, where applicable.

The Blender model and its rendered results should be included in the project documentation when completed. The current C++ prototype does not yet consume the Blender model directly.

## 6. Build and Run Instructions

### OpenGL Rasterization

Compile on macOS:

```bash
g++ terminal_raster.cpp -o terminal_raster \
-framework OpenGL -framework GLUT \
-Wno-deprecated-declarations
```

Run:

```bash
./terminal_raster
```

Expected result: A window displaying the 2D Pip-Girl terminal interface.

### CPU Ray Tracing

Compile:

```bash
g++ -std=c++11 terminal_ray.cpp -o terminal_ray
```

Run:

```bash
./terminal_ray
```

Open the generated image:

```bash
open terminal_ray.ppm
```

If necessary, convert the PPM image to PNG:

```bash
sips -s format png terminal_ray.ppm --out terminal_ray.png
open terminal_ray.png
```

## 7. Current Development Status

| Component | Current Status |
|---|---|
| 2D OpenGL terminal interface | Implemented |
| OpenGL geometric primitives | Implemented |
| Orthographic projection | Implemented |
| CPU camera ray generation | Implemented |
| AABB ray intersections | Implemented |
| Surface normal calculations | Implemented |
| Ambient and diffuse lighting | Implemented |
| Blender 3D model | Separate development component |
| Blender material and shader development | Further work needed |
| EEVEE and Cycles rendered comparisons | Further work needed |
| Rigid-body animation | Not demonstrated in this prototype |
| Armature / soft-body rigging | Not demonstrated in this prototype |
| Blender OBJ integration | Planned |
| Triangle-based ray tracing | Planned |
| Reflection and shadow calculations | Planned |
| Programmable OpenGL shaders | Planned |

## 8. Future Development

The next development goals are:

1. Refine the Blender model into a more detailed Pip-Girl design.
2. Develop more detailed materials, textures, and lighting.
3. Render the model using both EEVEE and Cycles.
4. Explore rigid-body animation and model deformation.
5. Export the Blender model as an OBJ file.
6. Integrate OBJ parsing into the CPU ray tracer and OpenGL rasterizer.
7. Expand the ray tracer to support triangle intersections, shadows, and reflections.
8. Improve the rasterizer to support 3D geometry and additional shader programs.
9. Compare the two rendering techniques using consistent geometry and camera positioning.

## 9. Learning Outcomes

This project connects several major concepts covered in CSCI 4620.

Through the prototype, I have practiced:
- Constructing geometric objects and representing them mathematically.
- Understanding the difference between rasterization and ray tracing.
- Building a camera coordinate system using vector operations.
- Calculating ray intersections with 3D geometry.
- Understanding surface normals and basic lighting calculations.
- Using OpenGL and GLUT to create and display geometric scenes.
- Organizing separate rendering approaches within one larger graphics project.

The project is an opportunity to combine techniques from earlier assignments into a more cohesive graphics application while continuing to develop my understanding of 3D modeling, rendering, and animation.