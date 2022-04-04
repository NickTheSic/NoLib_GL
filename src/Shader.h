/* date = April 4th 2022 9:53 am */

#ifndef _SHADER_H
#define _SHADER_H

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



#endif //_SHADER_H
