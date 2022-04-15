#include "RenderBatch.h"
#include "Debug.h"
#include "metGL.h"


void
init_render_batch(RenderBatch& batch,
    unsigned int amountToBatch)
{
    batch.maxVertices = 4 * amountToBatch;

    glGenVertexArrays(1, &batch.vao);
    glGenBuffers(1, &batch.vbo);
    glGenBuffers(1, &batch.ebo);

    glBindVertexArray(batch.vao);

    glBindBuffer(GL_ARRAY_BUFFER, batch.vbo);
    glBufferData(GL_ARRAY_BUFFER,
        size_t(amountToBatch) * size_t(4) * sizeof(VertextData),
        NULL, GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, batch.ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
        size_t(amountToBatch) * size_t(6) * sizeof(unsigned int),
        NULL, GL_DYNAMIC_DRAW);

    // param 1 = layout 0 = pos
    // param 2 = size of data
    // param 3 = GL Type
    // param 4 = should be converted to percent / false for floats true for int
    // param 5 = stride
    // param 6 = offset of data
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(VertextData), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(VertextData), (void*)(offsetof(VertextData, r)));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(VertextData), (void*)(offsetof(VertextData, tx)));
    glEnableVertexAttribArray(2);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void
init_render_batch(RenderBatch& batch,
    unsigned int verticeCount,
    unsigned int indiceCount,
    unsigned int amountToBatch)
{
    batch.maxVertices = verticeCount * amountToBatch;

    glGenVertexArrays(1, &batch.vao);
    glGenBuffers(1, &batch.vbo);
    glGenBuffers(1, &batch.ebo);

    glBindVertexArray(batch.vao);

    glBindBuffer(GL_ARRAY_BUFFER, batch.vbo);
    glBufferData(GL_ARRAY_BUFFER, 
        size_t(verticeCount) * size_t(amountToBatch) * sizeof(VertextData), 
        NULL, GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, batch.ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, 
        size_t(indiceCount) * size_t(amountToBatch) * sizeof(unsigned int), 
        NULL, GL_DYNAMIC_DRAW);

    // param 1 = layout 0 = pos
    // param 2 = size of data
    // param 3 = GL Type
    // param 4 = should be converted to percent / false for floats true for int
    // param 5 = stride
    // param 6 = offset of data
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(VertextData), (void*)0);
    glEnableVertexAttribArray(0);
  
    glVertexAttribPointer(1, 3, GL_UNSIGNED_BYTE, GL_TRUE,  sizeof(VertextData), (void*)(offsetof(VertextData, r)));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(VertextData), (void*)(offsetof(VertextData, tx)));
    glEnableVertexAttribArray(2);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void add_quad_to_render_batch(RenderBatch& batch,
    std::initializer_list<VertextData> vertices)
{
    if (batch.maxVertices < (vertices.size() + batch.vertices.size()))
    {
        if (vertices.size() > batch.maxVertices) { 
            dbglog("Max vertices will not contain the passed in vertices");
            __debugbreak(); 
        }

         end_render(batch);
    }

    glBindVertexArray(batch.vao);

    unsigned int io = batch.vertices.size();

    glBindBuffer(GL_ARRAY_BUFFER, batch.vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 
                    batch.vertices.size() * sizeof(VertextData), 
                    vertices.size() * sizeof(VertextData), 
                    vertices.begin());

    batch.vertices.insert(batch.vertices.end(), vertices);

    unsigned int indicesToAdd[] = { 0 + io, 1 + io, 2 + io, 2 + io, 3 + io, 0 + io };

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, batch.ebo);
    glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 
                    batch.indices.size() * sizeof(unsigned int), 
                    6 * sizeof(unsigned int), 
                    indicesToAdd);

    batch.indices.insert(batch.indices.end(), std::begin(indicesToAdd), std::end(indicesToAdd));
}

void start_render(RenderBatch& batch)
{
    glBindVertexArray(batch.vao);
    glUseProgram(batch.shader.program);
}

void end_render(RenderBatch& batch)
{
    glDrawElements(GL_TRIANGLES, batch.indices.size(), GL_UNSIGNED_INT, 0);

    batch.vertices.clear();
    batch.indices.clear();
}

void free_render_batch(RenderBatch& batch)
{
    glDeleteProgram(batch.shader.program);

    glDeleteBuffers(1, &batch.vbo);
    glDeleteBuffers(1, &batch.ebo);

    glDeleteVertexArrays(1, &batch.vao);
}