cmake_minimum_required(VERSION 3.10)

# Set the project name
project(LightFieldRenderer)

# Set C++ standard to 17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# --- Include Directories ---
# Add the 'vendor' directory so we can find our libraries
include_directories(vendor/glad/include vendor/GLFW/include vendor/glm vendor)

# --- Source Files ---
# Add GLAD's C file to be compiled
set(GLAD_SRC vendor/glad/glad.c)

# Find all our project's source files in the 'src' directory
file(GLOB_RECURSE SOURCES "src/*.cpp" "src/*.h")

# --- Create Executable ---
# This creates the final program named "LightFieldRenderer"
add_executable(LightFieldRenderer ${SOURCES} ${GLAD_SRC})

# --- Link Libraries (macOS) ---
find_package(OpenGL REQUIRED)

# Find and link GLFW (assuming it's installed via Homebrew or similar)
find_package(glfw3 REQUIRED)
target_link_libraries(LightFieldRenderer glfw)

# Link required macOS frameworks
find_library(Cocoa_FRAMEWORK Cocoa)
find_library(OpenGL_FRAMEWORK OpenGL)
find_library(IOKit_FRAMEWORK IOKit)
find_library(CoreFoundation_FRAMEWORK CoreFoundation)
target_link_libraries(LightFieldRenderer 
    ${Cocoa_FRAMEWORK} 
    ${OpenGL_FRAMEWORK} 
    ${IOKit_FRAMEWORK} 
    ${CoreFoundation_FRAMEWORK}
)

# --- Output Directory ---
# Put the final .exe file in the 'build' folder
set_target_properties(LightFieldRenderer PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

# --- Copy Shader/Data Files ---
file(COPY shaders DESTINATION ${CMAKE_BINARY_DIR})
file(COPY data DESTINATION ${CMAKE_BINARY_DIR})