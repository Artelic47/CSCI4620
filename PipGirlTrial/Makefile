# Build both rendering programs on macOS
CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra

GLFW_INCLUDE = -I../glfw-base/dependencies/include
GLFW_LIBRARY = ../glfw-base/dependencies/lib/mac_arm64/libglfw3.a
GLAD_SOURCE = ../glfw-base/src/glad.c
OPENGL_FRAMEWORKS = -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo

all: terminal_ray terminal_raster

# CPU ray tracer
terminal_ray: terminal_ray.cpp OBJLoader.cpp OBJLoader.h Mesh.h
	$(CXX) $(CXXFLAGS) terminal_ray.cpp OBJLoader.cpp -o terminal_ray

# GPU rasterizer using GLFW, GLAD, and GLSL shaders
terminal_raster: terminal_raster.cpp OBJLoader.cpp OBJLoader.h Mesh.h shaders/vertex.glsl shaders/fragment.glsl
	$(CXX) $(CXXFLAGS) $(GLFW_INCLUDE) terminal_raster.cpp OBJLoader.cpp $(GLAD_SOURCE) -o terminal_raster $(GLFW_LIBRARY) $(OPENGL_FRAMEWORKS)

clean:
	rm -f terminal_ray terminal_raster terminal_ray.ppm

.PHONY: all clean
