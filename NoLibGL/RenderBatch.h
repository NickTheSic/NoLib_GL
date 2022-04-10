#pragma once
#include <vector>
#include "Shader.h"

struct VertextData
{
    float x, y;
    unsigned char r, g, b;
};

struct RenderBatch
{
    unsigned int vbo;
    unsigned int vao;
    unsigned int ebo;

    Shader shader;

    std::vector<VertextData> vertices;
    std::vector<unsigned int> indices;
};

void init_render_batch(RenderBatch& batch, 
                  unsigned int vertexSizeInBytes = 16 * sizeof(float), 
                  unsigned int indiceSizeInBytes = sizeof(unsigned int) * 12);

void add_quad_to_render_batch(RenderBatch& batch,
    std::initializer_list<VertextData> vertices);

void start_render(RenderBatch& batch);

void end_render(RenderBatch& batch);

void simple_render_batch(RenderBatch& batch);
