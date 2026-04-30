#include "texture.h"
#include <iostream>

// This #define tells stb_image.h to include its implementation
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h" 

// UPDATED FUNCTION to load by index (1 to N)
// Assumes filenames are in the format: path/[index].png
// (e.g., data/1.png, data/2.png, ...)
GLuint loadLightFieldTextureArray(
    const std::string& dataPath, 
    int totalImages
) {
    GLuint textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D_ARRAY, textureID);

    int imgWidth, imgHeight, nrChannels;
    unsigned char* data;

    // --- First, load image 1 to get dimensions and allocate storage ---
    std::string firstImageName = dataPath + "1.png";
    data = stbi_load(firstImageName.c_str(), &imgWidth, &imgHeight, &nrChannels, 0);

    if (!data) {
        std::cout << "Failed to load base image: " << firstImageName << std::endl;
        stbi_image_free(data);
        return 0;
    }

    // Determine format
    GLenum format = GL_RGB;
    if (nrChannels == 1)
        format = GL_RED;
    else if (nrChannels == 3)
        format = GL_RGB;
    else if (nrChannels == 4)
        format = GL_RGBA;

    std::cout << "Loading Light Field: " << imgWidth << "x" << imgHeight 
              << ", Channels: " << nrChannels << std::endl;

    // Allocate storage for totalImages + 1 (so we can use layers 1-100)
    glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, format, imgWidth, imgHeight, totalImages + 1, 0, format, GL_UNSIGNED_BYTE, NULL);

    // Upload the first image to layer 1
    int layerIndex = 1;
    glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, layerIndex, imgWidth, imgHeight, 1, format, GL_UNSIGNED_BYTE, data);
    stbi_image_free(data);

    // --- Now, load all other images (from 2 to totalImages) ---
    for (int i = 2; i <= totalImages; ++i) {
        // Format the filename
        std::string filename = dataPath + std::to_string(i) + ".png";
        
        data = stbi_load(filename.c_str(), &imgWidth, &imgHeight, &nrChannels, 0);
        
        if (data) {
            layerIndex = i; // The layer index matches the file number
            glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, layerIndex, imgWidth, imgHeight, 1, format, GL_UNSIGNED_BYTE, data);
            stbi_image_free(data);
        } else {
            std::cout << "Failed to load image: " << filename << std::endl;
        }
    }
    
    std::cout << "Finished loading " << totalImages << " images." << std::endl;

    // Set texture parameters
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glBindTexture(GL_TEXTURE_2D_ARRAY, 0);
    return textureID;
}