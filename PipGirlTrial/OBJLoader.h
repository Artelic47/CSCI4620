#ifndef OBJLOADER_H
#define OBJLOADER_H

#include <string>
#include "Mesh.h"

// Reads an OBJ file and stores its geometry in a Mesh
bool loadOBJ(const std::string& filename, Mesh& mesh);

#endif 
