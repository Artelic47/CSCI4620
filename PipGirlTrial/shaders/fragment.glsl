#version 330 core

out vec4 FragColor;

uniform vec3 objectColor;

void main()
{
    // Assign a color to the rendered fragment
    FragColor = vec4(objectColor, 1.0);
}