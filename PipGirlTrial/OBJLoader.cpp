#include "OBJLoader.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>

// Converts an OBJ index into a C++ zero-based index
int convertIndex(int index, int size) {
    if (index > 0)
        return index - 1;
    
    if (index < 0)
        return size + index;

    return -1;
}

// Reads on face corner, such as 1/2/3 or 1//3
FaceVertex readFaceVertex(const std::string& text, const Mesh& mesh) {
    FaceVertex vertex = {-1, -1, -1};

    std::stringstream stream(text);
    std::string part;

    if (std::getline(stream, part, '/') && !part.empty())
        vertex.position = convertIndex(std::stoi(part), mesh.positions.size());
    
    if (std::getline(stream, part, '/') && !part.empty())
        vertex.texCoord = convertIndex(std::stoi(part), mesh.texCoords.size());

    if (std::getline(stream, part, '/') && !part.empty())
        vertex.normal= convertIndex(std::stoi(part), mesh.normals.size());

    return vertex;
}

// Loads vertex positions, texture coordinates, normals, and faces
bool loadOBJ(const std::string& filename, Mesh& mesh) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cout << "Could not open OBJ file: " << filename << std::endl;
        return false;
    }

    // Start with an empty mesh
    mesh = Mesh();

    std::string line;

    std::string currentMaterial = "default";

    // Read the OBJ file one line at a time
    while (std::getline(file, line)) {
        std::stringstream stream(line);
        std::string type;

        stream >> type; 

        if (type == "v") {
            Vec3 position;
            stream >> position.x >> position.y >> position.z;
            mesh.positions.push_back(position);
        }
        else if (type == "vt") {
            Vec2 texCoord;
            stream >> texCoord.x >> texCoord.y;
            mesh.texCoords.push_back(texCoord);
        }
        else if (type == "vn") {
            Vec3 normal;
            stream >> normal.x >> normal.y >> normal.z;
            mesh.normals.push_back(normal);
        }
        else if (type == "usemtl") {
            stream >> currentMaterial;
        }
        else if (type == "f") {
            std::vector<FaceVertex> face;
            std::string corner;

            // Read every vertex listed on this face
            while (stream >> corner) {
                face.push_back(readFaceVertex(corner, mesh));
            }

            // Convert the face into triangles using a triangle fan
            for (size_t i = 1; i + 1 < face.size(); i++) {
                Triangle triangle;

                triangle.corners[0] = face[0];
                triangle.corners[1] = face[i];
                triangle.corners[2] = face[i + 1];

                triangle.material = currentMaterial;

                mesh.triangles.push_back(triangle);
            }
        }
    }

    file.close();

    std::cout << "OBJ loaded successfully!" << std::endl;
    std::cout << "Vertices:" << mesh.positions.size() << std::endl;
    std::cout << "Triangles:" << mesh.triangles.size() << std::endl;

    return !mesh.positions.empty() && !mesh.triangles.empty();
}