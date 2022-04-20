#pragma once

void init_shader_using_code(unsigned int& shader, const char* vertexShaderSource, const char* fragmentShaderSource);
void init_colour_shader(unsigned int& shader);
void init_texture_shader(unsigned int& shader);
