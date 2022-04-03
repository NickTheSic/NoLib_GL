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

struct Mesh
{
    unsigned int vbo;
    unsigned int vao;
    unsigned int ebo;
    
    std::vector<float> vertices;
};

Mesh mesh;
Shader shader;

void init_rendering_triangle()
{
    mesh.vertices =
    {
        -0.5f, -0.5f,
        0.5f, -0.5f,
        0.0f,  0.5f
    };
    
    // setup buffers
    {
        glGenVertexArrays(1, &mesh.vao);
        glGenBuffers(1, &mesh.vbo);
        
        glBindVertexArray(mesh.vao);
        
        glBindBuffer(GL_ARRAY_BUFFER, mesh.vbo);
        glBufferData(GL_ARRAY_BUFFER, mesh.vertices.size() * sizeof(float), mesh.vertices.data(), GL_STATIC_DRAW);
        
        
        
    }
    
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

void render_triangle()
{
    glBindVertexArray(mesh.vao);
    
    glBindBuffer(GL_ARRAY_BUFFER, mesh.vbo);
    glBufferData(GL_ARRAY_BUFFER, mesh.vertices.size() * sizeof(float), mesh.vertices.data(), GL_DYNAMIC_DRAW);
    
    
    glVertexAttribPointer(0,3,GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    
    glDrawArrays(GL_TRIANGLES,0, 3);
}

#endif //_RENDERER_H
