#pragma once

struct Shader
{
    unsigned int program;
    unsigned int vertex;
    unsigned int fragment;
};

void init_shader_using_code(Shader& shader, const char* vertexShaderSource, const char* fragmentShaderSource);
void init_simple_shader(Shader& shader);
void init_colour_shader(Shader& shader);
void init_texture_shader(Shader& shader);
