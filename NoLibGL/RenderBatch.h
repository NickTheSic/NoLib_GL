#pragma once
#include <vector>
#include "Shader.h"

struct VertextData
{
    float x, y, tx, ty;
    unsigned char r, g, b;
};

struct RenderBatch
{
    unsigned int vbo;
    unsigned int vao;
    unsigned int ebo;

    unsigned int maxVertices;

    unsigned int shaderProgram;

    std::vector<VertextData> vertices;
    std::vector<unsigned int> indices;
};

void init_render_batch(RenderBatch& batch,
                    unsigned int amountToBatch);


void init_render_batch(RenderBatch& batch, 
                  unsigned int vertexCount,
                  unsigned int indiceCount,
                  unsigned int amountToBatch);

void add_quad_to_render_batch(RenderBatch& batch,
    std::initializer_list<VertextData> vertices);

void start_render(RenderBatch& batch);

void end_render(RenderBatch& batch);

void free_render_batch(RenderBatch& batch);