#pragma once
#include <vector>
#include "Shader.h"

struct RenderBatch
{
    unsigned int vbo;
    unsigned int vao;
    unsigned int ebo;

    Shader shader;

    std::vector<float> vertices;
    std::vector<float> textureCoords;
    std::vector<unsigned int> indices;
};

void init_render_batch(RenderBatch& batch, 
                  unsigned int vertexSizeInBytes = 16 * sizeof(float), 
                  unsigned int indiceSizeInBytes = sizeof(unsigned int) * 12);

void add_quad_to_render_batch(RenderBatch& batch, 
                              std::initializer_list<float> vertices,
    std::initializer_list<float> colours);

void start_render(RenderBatch& batch);

void end_render(RenderBatch& batch);

void simple_render_batch(RenderBatch& batch);
