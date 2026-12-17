/*
* Pip Girl Terminal - CPU Ray Tracer
* Loads a Blender OBJ model and renders its triangles using camera rays.
* Uses vector math, ray-triangle intersection, material colors, and diffuse lighting.
*/

#include <iostream>
#include <fstream>
#include <cmath>
#include <algorithm>
#include <vector>
#include <string>
#include "OBJLoader.h"

using namespace std;

const int WIDTH = 1280;
const int HEIGHT = 960;

// Simple 3D vector using (x, y, z)
struct Vec {
    double x, y, z;

    Vec operator+(Vec b) const {
        return {x + b.x, y + b.y, z + b.z};
    }

    Vec operator-(Vec b) const {
        return {x - b.x, y - b.y, z - b.z};
    }

    Vec operator*(double s) const {
        return {x * s, y * s, z * s};
    }
};

// Stores a triangle after conversion to ray-tracer coordinates
struct RenderTriangle {
    Vec a, b, c;
    string material;
};

// Calculates the dot product of two vectors
double dot(Vec a, Vec b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// Calculates the cross product of two vectors
Vec cross(Vec a, Vec b) {
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

// Changes a nonzero vector to have a length of one
Vec normalize(Vec v) {
    double length = sqrt(dot(v, v));

    if (length == 0)
        return {0, 0, 0};

    return v * (1.0 / length);
}

// Converts an imported Blender position into a ray-tracer vector
Vec getPosition(const Mesh& mesh, int index) {
    Vec3 p = mesh.positions[index];
    return {p.x, p.y, p.z};
}

// Checks whether a ray hits one triangle
bool intersectTriangle(
    Vec origin, Vec direction,
    Vec a, Vec b, Vec c,
    double& distance, Vec& normal
) {
    const double epsilon = 0.000001;

    Vec edge1 = b - a;
    Vec edge2 = c - a;

    Vec h = cross(direction, edge2);
    double determinant = dot(edge1, h);

    // The ray is parallel to the triangle
    if (fabs(determinant) < epsilon)
        return false;

    double inverse = 1.0 / determinant;

    Vec s = origin - a;
    double u = inverse * dot(s, h);

    if (u < 0.0 || u > 1.0)
        return false;

    Vec q = cross(s, edge1);
    double v = inverse * dot(direction, q);

    if (v < 0.0 || u + v > 1.0)
        return false;

    double t = inverse * dot(edge2, q);

    // Ignore intersections behind the camera
    if (t <= epsilon)
        return false;

    distance = t;

    // Calculate the triangle's surface normal
    normal = normalize(cross(edge1, edge2));

    // Make the normal face the camera ray
    if (dot(normal, direction) > 0)
        normal = normal * -1;

    return true;
}

// Checks whether a ray intersects a sphere around the model
bool intersectSphere(Vec origin, Vec direction, double radius) {
    double b = dot(origin, direction);
    double c = dot(origin, origin) - radius * radius;

    double discriminant = b * b - c;

    if (discriminant < 0)
        return false;

    double farDistance = -b + sqrt(discriminant);

    return farDistance > 0.000001;
}

// Returns a color based on the Blender material name
Vec getMaterialColor(const string& material) {

    if (material == "MAT_Cuff_Cushion")
        return {0.175, 0.056, 0.013};

    if (material == "MAT_Housing_Charcoal")
        return {0.175, 0.175, 0.175};

    if (material == "Material.001")
        return {0.008, 0.004, 0.012};

    if (material == "Material.007")
        return {0.025, 0.85, 0.008};

    if (material == "text2")
        return {0.95, 0.98, 1.0};

    // Default color for unrecognized materials
    return {0.30, 0.34, 0.32};
}

int main(int argc, char** argv) {

    // Load the Blender OBJ model
    string filename = "models/PipGirlTerminal2.obj";

    if (argc > 1)
        filename = argv[1];

    Mesh mesh;

    if (!loadOBJ(filename, mesh))
        return 1;

    // Find the smallest and largest vertex coordinates
    Vec minimum = getPosition(mesh, 0);
    Vec maximum = minimum;

    for (int i = 1; i < (int)mesh.positions.size(); i++) {
        Vec p = getPosition(mesh, i);

        minimum.x = min(minimum.x, p.x);
        minimum.y = min(minimum.y, p.y);
        minimum.z = min(minimum.z, p.z);

        maximum.x = max(maximum.x, p.x);
        maximum.y = max(maximum.y, p.y);
        maximum.z = max(maximum.z, p.z);
    }

    // Calculate the center and scale of the model
    Vec center = (minimum + maximum) * 0.5;

    double largest = max(
        maximum.x - minimum.x,
        max(maximum.y - minimum.y, maximum.z - minimum.z)
    );

    if (largest <= 0) {
        cerr << "Invalid model dimensions.\n";
        return 1;
    }

    double scale = 4.0 / largest;

    // Convert every OBJ triangle into ray-tracer coordinates once
    vector<RenderTriangle> triangles;
    double modelRadius = 0;

    for (int i = 0; i < (int)mesh.triangles.size(); i++) {
        Triangle triangle = mesh.triangles[i];

        RenderTriangle converted;

        converted.a =
            (getPosition(mesh, triangle.corners[0].position) - center) * scale;

        converted.b =
            (getPosition(mesh, triangle.corners[1].position) - center) * scale;

        converted.c =
            (getPosition(mesh, triangle.corners[2].position) - center) * scale;

        converted.material = triangle.material;

        // Find the farthest vertex from the model center
        modelRadius = max(
            modelRadius,
            sqrt(dot(converted.a, converted.a))
        );

        modelRadius = max(
            modelRadius,
            sqrt(dot(converted.b, converted.b))
        );

        modelRadius = max(
            modelRadius,
            sqrt(dot(converted.c, converted.c))
        );

        triangles.push_back(converted);
    }

    // Add a small margin around the model
    modelRadius += 0.01;

    // Create the output image
    ofstream image("terminal_ray.ppm");

    if (!image) {
        cerr << "Could not create output image.\n";
        return 1;
    }

    image << "P3\n" << WIDTH << " " << HEIGHT << "\n255\n";

    // Camera looking toward the terminal
    Vec target = {0, 0, 0};
    Vec camera = {0, 0, 9};

    Vec forward = normalize(target - camera);
    Vec right = normalize(cross(forward, {0, 1, 0}));
    Vec up = cross(right, forward);

    // Direction of the light source
    Vec light = normalize({-0.5, -1, 1});

    // Cast one ray through every pixel
    for (int y = 0; y < HEIGHT; y++) {

        for (int x = 0; x < WIDTH; x++) {

            // Calculate the pixel's position on the camera plane
            double u = (2.0 * x / WIDTH - 1.0) * 0.78;
            double v = (1.0 - 2.0 * y / HEIGHT) * 0.624;

            // Calculate the direction of this pixel's camera ray
            Vec direction = normalize(
                forward + right * u + up * v
            );

            // Set the background color
            Vec color = {0.025, 0.035, 0.03};

            double closest = 1e30;

            // Skip triangle tests when the ray misses the model
            if (intersectSphere(camera, direction, modelRadius)) {

                // Find the closest triangle hit by this camera ray
                for (int i = 0; i < (int)triangles.size(); i++) {

                    const RenderTriangle& triangle = triangles[i];

                    double distance;
                    Vec normal;

                    if (intersectTriangle(
                        camera,
                        direction,
                        triangle.a,
                        triangle.b,
                        triangle.c,
                        distance,
                        normal
                    ) && distance < closest) {

                        closest = distance;

                        // Get the color assigned to the Blender material
                        Vec baseColor = getMaterialColor(triangle.material);

                        // Calculate diffuse lighting
                        double brightness = max(0.0, dot(normal, light));

                        // Add ambient lighting
                        brightness = 0.30 + 0.70 * brightness;

                        color = baseColor * brightness;

                        // Keep the green display bright and readable
                        if (triangle.material == "Material.007")
                            color = {0.025, 0.85, 0.015};

                        // Make the terminal lettering bright
                        if (triangle.material == "text2")
                            color = {1.0, 1.0, 0.85};
                    }
                }
            }

            // Convert color values to the 0-255 range
            int r = int(max(0.0, min(1.0, color.x)) * 255);
            int g = int(max(0.0, min(1.0, color.y)) * 255);
            int b = int(max(0.0, min(1.0, color.z)) * 255);

            // Write the pixel into the PPM image
            image << r << " " << g << " " << b << "\n";
        }
    }

    image.close();

    cout << "Created terminal_ray.ppm from " << filename << endl;
    cout << "Rendered triangles: " << triangles.size() << endl;

    return 0;
}
