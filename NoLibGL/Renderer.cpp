#include "Renderer.h"
#include "DebugLog.h"
#include "metGL.h"

void
init_render_batch(RenderBatch& batch,
    unsigned int vertexSizeInBytes /*= 16 * sizeof(float)*/,
    unsigned int indiceSizeInBytes /*= sizeof(unsigned int) * 12*/)
{
    glGenVertexArrays(1, &batch.vao);
    glGenBuffers(1, &batch.vbo);
    glGenBuffers(1, &batch.ebo);

    glBindVertexArray(batch.vao);

    glBindBuffer(GL_ARRAY_BUFFER, batch.vbo);
    glBufferData(GL_ARRAY_BUFFER, vertexSizeInBytes, NULL, GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, batch.ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indiceSizeInBytes, NULL, GL_DYNAMIC_DRAW);

    // param 1 = layout 0 = pos
    // param 2 = size of data = vec2, 2
    // param 3
    // param 4 = false since we are using floats and don't need to convert to a percentage, I think
    // stride = in this case 2 for each set of flaots?
    //param 5 = offset of data, 0 since it is the start
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);

    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void start_render(RenderBatch& batch)
{
    glBindVertexArray(batch.vao);
    glUseProgram(batch.shader.program);
}

void end_render(RenderBatch& batch)
{
    glDrawElements(GL_TRIANGLES, batch.indices.size(), GL_UNSIGNED_INT, 0);
}

void render_batch(RenderBatch& batch)
{
    glBindVertexArray(batch.vao);
    glDrawElements(GL_TRIANGLES, batch.indices.size(), GL_UNSIGNED_INT, 0);
}