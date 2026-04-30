#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

// Our texture array
uniform sampler2DArray u_TextureArray;

// Our "virtual camera" position, controlled by the mouse
// x and y will go from 0.0 to 1.0
uniform vec2 u_CameraPos; 

// The dimensions of our image grid (e.g., 10x10)
const float GRID_WIDTH = 10.0;
const float GRID_HEIGHT = 10.0;

void main() {
    // 1. Calculate the scaled camera coordinates in "grid space"
    //    (e.g., mouse at (0.5, 0.5) -> (5.0, 5.0) in a 10x10 grid)
    float camX = u_CameraPos.x * (GRID_WIDTH - 1.0);
    float camY = u_CameraPos.y * (GRID_HEIGHT - 1.0);

    // 2. Find the four "corner" images surrounding our virtual camera
    float x_floor = floor(camX);
    float y_floor = floor(camY);
    float x_ceil = ceil(camX);
    float y_ceil = ceil(camY);

    // 3. Calculate the layer index for each of these 4 images
    float layer00 = y_floor * GRID_WIDTH + x_floor; // Bottom-left
    float layer01 = y_ceil  * GRID_WIDTH + x_floor; // Top-left
    float layer10 = y_floor * GRID_WIDTH + x_ceil;  // Bottom-right
    float layer11 = y_ceil  * GRID_WIDTH + x_ceil;  // Top-right

    // 4. Sample the color from all four images at the current pixel's texture coordinate
    vec4 color00 = texture(u_TextureArray, vec3(TexCoords, layer00));
    vec4 color01 = texture(u_TextureArray, vec3(TexCoords, layer01));
    vec4 color10 = texture(u_TextureArray, vec3(TexCoords, layer10));
    vec4 color11 = texture(u_TextureArray, vec3(TexCoords, layer11));

    // 5. Calculate the "mix" factors (this is Bilinear Interpolation)
    float tx = fract(camX); // How far (0-1) between left and right images
    float ty = fract(camY); // How far (0-1) between bottom and top images

    // 6. Perform the interpolation
    vec4 color_bottom = mix(color00, color10, tx); // Blend bottom-left and bottom-right
    vec4 color_top = mix(color01, color11, tx);    // Blend top-left and top-right
    vec4 finalColor = mix(color_bottom, color_top, ty); // Blend the bottom and top results

    FragColor = finalColor;
}