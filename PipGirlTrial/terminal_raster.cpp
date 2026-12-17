/*
 * Pip Girl Terminal - GPU Rasterizer
 *
 * Loads the Blender-exported Pip Girl OBJ model.
 * Uses OpenGL, GLFW, GLAD, VAOs, VBOs, and GLSL shaders
 * to rasterize the model's triangles on the GPU.
 */

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <string>
#include <cmath>

#include "OBJLoader.h"
#include "compile_shader_program.h"
#include "file_util.h"

const int WINDOW_WIDTH = 1000;
const int WINDOW_HEIGHT = 750;

float dot(Vec3 a, Vec3 b) {
    return a.x*b.x + a.y*b.y + a.z*b.z;
}

Vec3 subtract(Vec3 a, Vec3 b) {
    return {a.x-b.x, a.y-b.y, a.z-b.z};
}

Vec3 cross(Vec3 a, Vec3 b) {
    return {
        a.y*b.z - a.z*b.y,
        a.z*b.x - a.x*b.z,
        a.x*b.y - a.y*b.x
    };
}

Vec3 normalize(Vec3 v) {
    float length = std::sqrt(dot(v, v));

    if (length == 0.0f)
        return {0, 0, 0};

    return {v.x/length, v.y/length, v.z/length};
}

// Creates a view matrix for the camera.
void createViewMatrix(float matrix[16]) {
    Vec3 eye = {0, 0, 4};
    Vec3 target = {0, 0, 0};
    Vec3 worldUp = {0, 1, 0};

    Vec3 forward = normalize(subtract(target, eye));
    Vec3 right = normalize(cross(forward, worldUp));
    Vec3 up = cross(right, forward);

    float result[16] = {
        right.x, up.x, -forward.x, 0,
        right.y, up.y, -forward.y, 0,
        right.z, up.z, -forward.z, 0,
        -dot(right, eye), -dot(up, eye), dot(forward, eye), 1
    };

    for (int i = 0; i < 16; i++)
        matrix[i] = result[i];
}

// Creates a perspective projection matrix.
void createProjectionMatrix(float matrix[16], float aspect) {
    float nearPlane = 0.1f;
    float farPlane = 100.0f;
    float fov = 45.0f * 3.14159265f / 180.0f;

    float scale = 1.0f / std::tan(fov / 2.0f);

    for (int i = 0; i < 16; i++)
        matrix[i] = 0.0f;

    matrix[0] = scale / aspect;
    matrix[5] = scale;
    matrix[10] = (farPlane + nearPlane) / (nearPlane - farPlane);
    matrix[11] = -1.0f;
    matrix[14] = (2.0f * farPlane * nearPlane) /
                 (nearPlane - farPlane);
}

// Selects a display color for each OBJ material.
Vec3 getMaterialColor(const std::string& material) {
    if (material == "MAT_Cuff_Cushion")
        return {0.55f, 0.25f, 0.10f};

    if (material == "MAT_Housing_Charcoal")
        return {0.30f, 0.32f, 0.34f};

    if (material == "Material.001")
        return {0.06f, 0.04f, 0.08f};

    if (material == "Material.007")
        return {0.05f, 0.85f, 0.08f};

    if (material == "text2")
        return {0.95f, 0.98f, 1.0f};

    return {0.65f, 0.65f, 0.65f};
}

struct GPUMesh {
    GLuint VAO;
    GLuint VBO;
    GLsizei vertexCount;
    Vec3 color;
};

// Window resizing updates the viewport.
void framebufferSizeCallback(GLFWwindow* window, int width, int height) {
    (void)window;
    glViewport(0, 0, width, height);
}

int main() {
    // Initialize GLFW.
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW." << std::endl;
        return -1;
    }

    // Request a modern OpenGL context supported by macOS.
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    GLFWwindow* window = glfwCreateWindow(
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        "Pip Girl - GPU Rasterizer",
        NULL,
        NULL
    );

    if (!window) {
        std::cerr << "Failed to create OpenGL window." << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

    // Load OpenGL functions through GLAD.
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD." << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    std::cout << "OpenGL version: "
              << glGetString(GL_VERSION) << std::endl;

    // Load the Blender-exported OBJ model.
    Mesh mesh;

    if (!loadOBJ("models/PipGirlTerminal2.obj", mesh)) {
        std::cerr << "Could not load Pip Girl OBJ model." << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    // Find the model's bounding box.
    Vec3 minimum = {
        mesh.positions[0].x,
        mesh.positions[0].y,
        mesh.positions[0].z
    };

    Vec3 maximum = minimum;

    for (const Vec3& position : mesh.positions) {
        minimum.x = std::min(minimum.x, position.x);
        minimum.y = std::min(minimum.y, position.y);
        minimum.z = std::min(minimum.z, position.z);

        maximum.x = std::max(maximum.x, position.x);
        maximum.y = std::max(maximum.y, position.y);
        maximum.z = std::max(maximum.z, position.z);
    }

    // Calculate the center and scale of the model.
    Vec3 center = {
        (minimum.x + maximum.x) / 2.0f,
        (minimum.y + maximum.y) / 2.0f,
        (minimum.z + maximum.z) / 2.0f
    };

    float largestDimension = std::max(
        maximum.x - minimum.x,
        std::max(
            maximum.y - minimum.y,
            maximum.z - minimum.z
        )
    );

    if (largestDimension <= 0.0f) {
        std::cerr << "Invalid model dimensions." << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    float modelScale = 2.0f / largestDimension;

    // Group triangle positions by their OBJ material.
    std::map<std::string, std::vector<float>> materialVertices;

    for (const Triangle& triangle : mesh.triangles) {
        for (int corner = 0; corner < 3; corner++) {
            int index = triangle.corners[corner].position;

            if (index < 0 || index >= (int)mesh.positions.size())
                continue;

            Vec3 position = {
                mesh.positions[index].x,
                mesh.positions[index].y,
                mesh.positions[index].z
            };

            // Center and scale each vertex.
            position.x = (position.x - center.x) * modelScale;
            position.y = (position.y - center.y) * modelScale;
            position.z = (position.z - center.z) * modelScale;

            std::vector<float>& vertices =
                materialVertices[triangle.material];

            vertices.push_back(position.x);
            vertices.push_back(position.y);
            vertices.push_back(position.z);
        }
    }

    // Compile the project's own vertex and fragment shaders.
    char* vertexShaderSource = load_file("shaders/vertex.glsl");
    char* fragmentShaderSource = load_file("shaders/fragment.glsl");

    GLuint shaderProgram =
        compileShaderProgram(vertexShaderSource, fragmentShaderSource);

    free(vertexShaderSource);
    free(fragmentShaderSource);

    // Create GPU buffers for each material group.
    std::vector<GPUMesh> gpuMeshes;

    for (const auto& group : materialVertices) {
        if (group.second.empty())
            continue;

        GPUMesh gpuMesh;

        gpuMesh.vertexCount =
            (GLsizei)(group.second.size() / 3);

        gpuMesh.color = getMaterialColor(group.first);

        glGenVertexArrays(1, &gpuMesh.VAO);
        glGenBuffers(1, &gpuMesh.VBO);

        glBindVertexArray(gpuMesh.VAO);

        glBindBuffer(GL_ARRAY_BUFFER, gpuMesh.VBO);

        glBufferData(
            GL_ARRAY_BUFFER,
            group.second.size() * sizeof(float),
            group.second.data(),
            GL_STATIC_DRAW
        );

        // Attribute zero contains each vertex's XYZ position.
        glVertexAttribPointer(
            0,
            3,
            GL_FLOAT,
            GL_FALSE,
            3 * sizeof(float),
            (void*)0
        );

        glEnableVertexAttribArray(0);

        gpuMeshes.push_back(gpuMesh);

        std::cout << "Uploaded material: " << group.first
                  << " (" << gpuMesh.vertexCount / 3
                  << " triangles)" << std::endl;
    }

    // Set up the transformation matrices.
    float modelMatrix[16] = {
        1, 0, 0, 0,
        0, 1, 0, 0,
        0, 0, 1, 0,
        0, 0, 0, 1
    };

    float viewMatrix[16];
    float projectionMatrix[16];

    createViewMatrix(viewMatrix);
    createProjectionMatrix(
        projectionMatrix,
        (float)WINDOW_WIDTH / WINDOW_HEIGHT
    );

    GLint modelLocation =
        glGetUniformLocation(shaderProgram, "model");

    GLint viewLocation =
        glGetUniformLocation(shaderProgram, "view");

    GLint projectionLocation =
        glGetUniformLocation(shaderProgram, "projection");

    GLint colorLocation =
        glGetUniformLocation(shaderProgram, "objectColor");

    // Enable depth testing for correct 3D visibility.
    glEnable(GL_DEPTH_TEST);

    glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

    std::cout << "GPU rasterizer initialized." << std::endl;
    std::cout << "Press ESC to close the window." << std::endl;

    // Main rendering loop.
    while (!glfwWindowShouldClose(window)) {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);

        glClearColor(0.035f, 0.045f, 0.035f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(shaderProgram);

        // Send transformation matrices to the vertex shader.
        glUniformMatrix4fv(
            modelLocation, 1, GL_FALSE, modelMatrix
        );

        glUniformMatrix4fv(
            viewLocation, 1, GL_FALSE, viewMatrix
        );

        glUniformMatrix4fv(
            projectionLocation, 1, GL_FALSE, projectionMatrix
        );

        // Draw every material group as GPU triangles.
        for (const GPUMesh& gpuMesh : gpuMeshes) {
            glUniform3f(
                colorLocation,
                gpuMesh.color.x,
                gpuMesh.color.y,
                gpuMesh.color.z
            );

            glBindVertexArray(gpuMesh.VAO);

            glDrawArrays(
                GL_TRIANGLES,
                0,
                gpuMesh.vertexCount
            );
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Release GPU resources.
    for (const GPUMesh& gpuMesh : gpuMeshes) {
        glDeleteBuffers(1, &gpuMesh.VBO);
        glDeleteVertexArrays(1, &gpuMesh.VAO);
    }

    glDeleteProgram(shaderProgram);

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
