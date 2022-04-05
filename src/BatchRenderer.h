/* date = April 4th 2022 9:56 am */

#ifndef _BATCH_RENDERER_H
#define _BATCH_RENDERER_H
#include <gl/GL.h>
#include "GLLoader.h"
#include "Shader.h"

struct RenderBatch
{
    unsigned int vbo;
    unsigned int vao;
    unsigned int ebo;
    
    unsigned int frameDrawCount;
    
    // a shader that the batch uses?
    //Shader shader;
    
    // vertices might have a different set of data other than position
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
};

void init_render_batch(RenderBatch& batch)
{
    glGenVertexArrays(1, &batch.vao);
    glGenBuffers(1, &batch.vbo);
    glGenBuffers(1, &batch.ebo);
    
    glBindVertexArray(batch.vao);
    
    glBindBuffer(GL_ARRAY_BUFFER, batch.vbo);
    glBufferData(GL_ARRAY_BUFFER, 16 * sizeof(float), NULL, GL_DYNAMIC_DRAW);
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, batch.ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * 12, NULL, GL_DYNAMIC_DRAW);
    
    // param 1 = layout 0 = pos
    // param 2 = size of data = vec2, 2
    // param 3
    // param 4 = false since we are using floats and don't need to convert to a percentage, I think
    // stride = in this case 2 for each set of flaots?
    //param 5 = offset of data, 0 since it is the start
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2*sizeof(float), (void*)0);
    
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0); 
    glBindVertexArray(0); 
}

void render_batch(RenderBatch& batch)
{
    glBindVertexArray(batch.vao);
    glDrawElements(GL_TRIANGLES, batch.indices.size(), GL_UNSIGNED_INT, 0);
}

void start_render_batch(RenderBatch& batch)
{
    batch.frameDrawCount = 0;
    glBindVertexArray(batch.vao);
}

void add_to_batch(RenderBatch& batch, float* verts, size_t vertSize, unsigned int* indices, size_t indiceSize)
{
    batch.vertices.insert(batch.vertices.end(), verts[0], verts[vertSize]);
    batch.indices.insert(batch.indices.end(), indices[0], verts[indiceSize]);
}

void end_render_batch(RenderBatch& batch)
{
    glDrawElements(GL_TRIANGLES, batch.indices.size(), GL_UNSIGNED_INT, 0);
    
    batch.vertices.clear();
    batch.indices.clear();
    
    batch.frameDrawCount++;
}


#endif //_BATCH_RENDERER_H
