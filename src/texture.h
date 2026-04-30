#ifndef TEXTURE_H
#define TEXTURE_H

#include <glad/glad.h>
#include <string>

// UPDATED declaration
// Loads a 2D Texture Array from a list of indexed images
// Assumes filenames are in the format: path/[index].png
// (e.g., data/1.png, data/2.png, ...)
GLuint loadLightFieldTextureArray(
    const std::string& dataPath, 
    int totalImages
);

#endif