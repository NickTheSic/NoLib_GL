#pragma once
#include <vector>
#include "Shader.h"

struct RenderBatch
{
    unsigned int vbo;
    unsigned int vao;
    unsigned int ebo;

    Shader shader;

    // vertices might have a different set of data other than position
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
};

void init_render_batch(RenderBatch& batch, 
                  unsigned int vertexSizeInBytes = 16 * sizeof(float), 
                  unsigned int indiceSizeInBytes = sizeof(unsigned int) * 12);

void start_render(RenderBatch& batch);

void end_render(RenderBatch& batch);

void render_batch(RenderBatch& batch);

