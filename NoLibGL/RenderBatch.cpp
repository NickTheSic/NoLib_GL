#include "RenderBatch.h"
#include "DebugLog.h"
#include "metGL.h"

void
init_render_batch(RenderBatch& batch,
    unsigned int vertexSizeInBytes,
    unsigned int indiceSizeInBytes)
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
    // param 2 = size of data
    // param 3 = GL Type
    // param 4 = should be converted to percent / false for floats true for int
    // param 5 = stride
    // param 6 = offset of data
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(VertextData), (void*)0);
    glEnableVertexAttribArray(0);
  
    glVertexAttribPointer(1, 3, GL_UNSIGNED_BYTE,  GL_TRUE,  sizeof(VertextData), (void*)(offsetof(VertextData, r)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void add_quad_to_render_batch(RenderBatch& batch,
    std::initializer_list<VertextData> vertices)
{
    glBindVertexArray(batch.vao);

    unsigned int io = batch.vertices.size();
    batch.vertices.insert(batch.vertices.end(), vertices);

    glBindBuffer(GL_ARRAY_BUFFER, batch.vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 
                    0, //batch.vertices.size() * sizeof(VertextData), 
                    batch.vertices.size() * sizeof(VertextData), batch.vertices.data());

    batch.indices.insert(batch.indices.end(), { 0 + io, 1 + io, 2 + io, 2 + io, 3 + io, 0 + io });
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, batch.ebo);
    glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 
                    0, 
                    6 * sizeof(unsigned int), batch.indices.data());

}

void 
add_quad_to_render_batch(RenderBatch& batch,
      std::initializer_list<float> vertices,
      std::initializer_list<float> colours)
{
    glBindVertexArray(batch.vao);

    //indice offset
    unsigned int io = batch.vertices.size();
    //batch.vertices.insert(batch.vertices.end(), vertices);

    glBindBuffer(GL_ARRAY_BUFFER, batch.vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, vertices.size()*sizeof(float), vertices.begin());

    //batch.vertices.insert(batch.vertices.end(), colours);
    glBufferSubData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), colours.size() * sizeof(float), colours.begin());


    batch.indices.insert(batch.indices.end(), {0+io, 1+io, 2+io, 2+io, 3+io, 0+io});

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, batch.ebo);
    glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, batch.indices.size()*sizeof(unsigned int), batch.indices.data());

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)(8 * sizeof(float)));
    glEnableVertexAttribArray(1);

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

void simple_render_batch(RenderBatch& batch)
{
    glBindVertexArray(batch.vao);
    glUseProgram(batch.shader.program);
    glDrawElements(GL_TRIANGLES, batch.indices.size(), GL_UNSIGNED_INT, 0);
}