/* date = April 2nd 2022 1:55 am */

#ifndef _RENDERER_H
#define _RENDERER_H

#include <gl/GL.h>
#include <vector>
#include "GLLoader.h"

struct Shader
{
    unsigned int program;
    unsigned int vertex;
    unsigned int fragment;
};

Shader shader;

void init_simple_shader()
{
    // load vertex shader
    {
        const char *vertexShaderSource = "#version 330 core\n"
            "layout (location = 0) in vec3 aPos;\n"
            "void main()\n"
            "{\n"
            "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
            "}\0";
        
        shader.vertex = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(shader.vertex, 1, &vertexShaderSource, 0);
        glCompileShader(shader.vertex);
        
        // check the vertex shader error
        {
            int  success;
            glGetShaderiv(shader.vertex, GL_COMPILE_STATUS, &success);
            
            if(!success)
            {
                char infoLog[512];
                glGetShaderInfoLog(shader.vertex, 512, NULL, infoLog);
                dbglog("ERROR::SHADER::VERTEX::COMPILATION_FAILED\n");
                dbglog(infoLog);
            }
        }
    }
    
    // load fragment shader
    {
        const char *fragmentShaderSource = "#version 330 core\n"
            "out vec4 FragColor;\n"
            "void main(){\n"
            "FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
            "}";
        
        shader.fragment= glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(shader.fragment, 1, &fragmentShaderSource, 0);
        glCompileShader(shader.fragment);
        
        // check the fragment shader error
        {
            int  success;
            glGetShaderiv(shader.fragment, GL_COMPILE_STATUS, &success);
            
            if(!success)
            {
                char infoLog[512];
                glGetShaderInfoLog(shader.fragment, 512, NULL, infoLog);
                dbglog("ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n");
                dbglog(infoLog);
            }
        }
    }
    
    shader.program = glCreateProgram();
    glAttachShader(shader.program, shader.vertex);
    glAttachShader(shader.program, shader.fragment);
    glLinkProgram(shader.program);
    
    // check the vertex shader error
    {
        int  success;
        char infoLog[512];
        glGetProgramiv(shader.program, GL_LINK_STATUS, &success);
        
        if(!success)
        {
            glGetShaderInfoLog(shader.program, 512, NULL, infoLog);
            dbglog("ERROR::PROGRAM::LINK_FAILED\n");
            dbglog(infoLog);
        }
    }
    
    glUseProgram(shader.program);
    
    glDeleteShader(shader.vertex);
    glDeleteShader(shader.fragment);
}


struct Mesh
{
    unsigned int vbo;
    unsigned int vao;
    unsigned int ebo;
    
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
};

void init_mesh(Mesh& mesh)
{
    glGenVertexArrays(1, &mesh.vao);
    glGenBuffers(1, &mesh.vbo);
    glGenBuffers(1, &mesh.ebo);
    
    glBindVertexArray(mesh.vao);
    
    glBindBuffer(GL_ARRAY_BUFFER, mesh.vbo);
    glBufferData(GL_ARRAY_BUFFER, mesh.vertices.size() * sizeof(float), mesh.vertices.data(), GL_STATIC_DRAW);
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(mesh.indices), mesh.indices.data(), GL_STATIC_DRAW);
    
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2*sizeof(float), (void*)0);
    
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0); 
    glBindVertexArray(0); 
}

void render_mesh(Mesh& mesh)
{
    glBindVertexArray(mesh.vao);
    glDrawElements(GL_TRIANGLES, mesh.indices.size(), GL_UNSIGNED_INT, 0);
}

void delete_mesh(Mesh& mesh)
{
    glDeleteVertexArrays(1, &mesh.vao);
    glDeleteBuffers(1, &mesh.vbo);
    glDeleteBuffers(1, &mesh.ebo);
}


struct RenderBatch
{
    unsigned int vbo;
    unsigned int vao;
    unsigned int ebo;
    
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
    glBufferData(GL_ARRAY_BUFFER, 8 * sizeof(float), NULL, GL_DYNAMIC_DRAW);
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, batch.ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * 6, NULL, GL_DYNAMIC_DRAW);
    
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

#endif //_RENDERER_H
