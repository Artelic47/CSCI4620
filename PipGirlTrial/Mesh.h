#ifndef MESH_H
#define MESH_H

#include <vector>
#include <string>

// Stores a 2D texture coordinate
struct Vec2{
    float x, y;
};

// Stores a 3D position or normal
struct Vec3 {
    float x, y, z;
};

// Stores the three OBJ indices for one face corner
struct FaceVertex {
    int position;
    int texCoord;
    int normal;
};

// Every triangle has three corners
struct Triangle {
    FaceVertex corners[3];
    std::string material;
};

// Stores all geometry imported from an OBJ file
struct Mesh {
    std::vector<Vec3> positions;
    std::vector<Vec2> texCoords;
    std::vector<Vec3> normals;
    std::vector<Triangle> triangles;
};

#endif 