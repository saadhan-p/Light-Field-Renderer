#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include "shader.h"
#include "texture.h"

#include <iostream>

// --- Settings ---
const unsigned int SCR_WIDTH = 1280;
const unsigned int SCR_HEIGHT = 720;

// --- Light Field Data ---
const int GRID_WIDTH = 10;
const int GRID_HEIGHT = 10;
const int TOTAL_IMAGES = 100; // 10 * 10

// !! IMPORTANT: This is your path to the images !!
// "data/" assumes they are in a folder named 'data'
// If 1.png is in the SAME folder as your .exe, change this to:
// const std::string LIGHTFIELD_DATAPATH = ""; 
const std::string LIGHTFIELD_DATAPATH = "data/"; 

// Callback for window resize
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
// Callback for processing input
void processInput(GLFWwindow *window);


int main() {
    // --- 1. Initialize GLFW & GLAD ---
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Light Field Renderer", NULL, NULL);
    if (window == NULL) { /* ... error check ... */ }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) { /* ... error check ... */ }

    // --- 2. Build Shaders & Load Textures ---
    Shader lightFieldShader("shaders/lightfield.vert", "shaders/lightfield.frag");
    
    std::cout << "Loading textures..." << std::endl;
    // !! UPDATED: Call the new function with the path and total !!
    GLuint lightFieldTextureID = loadLightFieldTextureArray(LIGHTFIELD_DATAPATH, TOTAL_IMAGES);
    
    if (lightFieldTextureID == 0) {
        std::cout << "Failed to load texture array. Exiting." << std::endl;
        glfwTerminate();
        return -1;
    }

    // --- 3. Create Full-Screen Quad ---
    float quadVertices[] = { 
        -1.0f,  1.0f,  0.0f, 1.0f, -1.0f, -1.0f,  0.0f, 0.0f,  1.0f, -1.0f,  1.0f, 0.0f,
        -1.0f,  1.0f,  0.0f, 1.0f,  1.0f, -1.0f,  1.0f, 0.0f,  1.0f,  1.0f,  1.0f, 1.0f
    };
    unsigned int quadVAO, quadVBO;
    glGenVertexArrays(1, &quadVAO);
    glGenBuffers(1, &quadVBO);
    glBindVertexArray(quadVAO);
    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), &quadVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glBindVertexArray(0);

    // --- 4. Configure Shader Uniforms ---
    lightFieldShader.use();
    lightFieldShader.setInt("u_TextureArray", 0); 
    lightFieldShader.setInt("u_GridWidth", GRID_WIDTH);
    lightFieldShader.setInt("u_GridHeight", GRID_HEIGHT);

    // --- 5. Render Loop ---
    std::cout << "Setup complete. Starting render loop." << std::endl;
    while (!glfwWindowShouldClose(window)) {
        processInput(window);

        double mouseX, mouseY;
        glfwGetCursorPos(window, &mouseX, &mouseY);
        
        int winWidth, winHeight;
        glfwGetWindowSize(window, &winWidth, &winHeight);
        float camX = (float)mouseX / (float)winWidth;
        float camY = 1.0f - ((float)mouseY / (float)winHeight); 
        camX = glm::clamp(camX, 0.0f, 1.0f);
        camY = glm::clamp(camY, 0.0f, 1.0f);

        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        lightFieldShader.use();
        lightFieldShader.setVec2("u_CameraPos", camX, camY);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D_ARRAY, lightFieldTextureID);

        glBindVertexArray(quadVAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // --- 6. Cleanup ---
    glDeleteVertexArrays(1, &quadVAO);
    glDeleteBuffers(1, &quadVBO);
    glDeleteTextures(1, &lightFieldTextureID);
    glDeleteProgram(lightFieldShader.ID);

    glfwTerminate();
    return 0;
}

// Function definitions for callbacks
void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow *window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}