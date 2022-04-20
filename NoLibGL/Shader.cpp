#include "Shader.h"
#include "Debug.h"
#include "metGL.h"

void
compile_shader(unsigned int& shader, unsigned int type, const char* shaderSource)
{
    shader = glCreateShader(type);
    glShaderSource(shader, 1, &shaderSource, 0);
    glCompileShader(shader);

    int  success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        char infoLog[512];
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        dbglog("Error compiling shader: " << type);
        dbglog(infoLog);
    }
}

void
init_shader_using_code(unsigned int& program,
    const char* vertexShaderSource,
    const char* fragmentShaderSource)
{

    unsigned int vertex, fragment;

    compile_shader(vertex, GL_VERTEX_SHADER, vertexShaderSource);
    compile_shader(fragment, GL_FRAGMENT_SHADER, fragmentShaderSource);

    program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);

    // check program error
    {
        int  success;
        char infoLog[512];
        glGetProgramiv(program, GL_LINK_STATUS, &success);

        if (!success)
        {
            glGetShaderInfoLog(program, 512, NULL, infoLog);
            dbglog("Error linking Shader Program");
            dbglog(infoLog);
        }
    }

    glUseProgram(program);

    glDeleteShader(vertex);
    glDeleteShader(fragment);
}

void 
init_colour_shader(unsigned int& shader)
{
    const char* vertexShaderSource = "#version 330 core   \n"
        "layout (location = 0) in vec2 aPos;              \n"
        "layout (location = 1) in vec3 aColour;           \n"
        "uniform vec2 u_WorldSize;                        \n"
        "out vec4 oColour;                                \n"
        "void main()                                      \n"
        "{                                                \n"
        "   oColour = vec4(aColour, 1.0);                 \n"
        "   gl_Position = vec4(aPos.xy/u_WorldSize, 0.0, 1.0);        \n"
        "}                                                \0";

    const char* fragmentShaderSource = "#version 330 core \n"
        "out vec4 FragColor;                              \n"
        "in vec4 oColour;                                 \n"
        "void main(){                                     \n"
        "FragColor = oColour;                             \n"
        "}                                                \0";

    init_shader_using_code(shader, vertexShaderSource, fragmentShaderSource);
}

void
init_texture_shader(unsigned int& shader)
{
    const char* vertexShaderSource = "#version 330 core           \n"
        "layout (location = 0) in vec2 aPos;                      \n"
        "layout (location = 1) in vec3 aColour;                   \n"
        "layout (location = 2) in vec2 aTexCoord;                 \n"
        "uniform vec2 u_WorldSize;                                \n"
        "out vec4 oColour;                                        \n"
        "out vec2 oTexCoord;                                      \n"
        "void main()                                              \n"
        "{                                                        \n"
        "   oColour = vec4(aColour, 1.0);                         \n"
        "   oTexCoord = aTexCoord;                                \n"
        "   vec2 pos = aPos/(u_WorldSize*0.5);                    \n"
        "   gl_Position = vec4(pos, 0.0, 1.0);                    \n"
        "}                                                        \0";

    const char* fragmentShaderSource = "#version 330 core         \n"
        "out vec4 FragColor;                                      \n"
        "in vec4 oColour;                                         \n"
        "in vec2 oTexCoord;                                       \n"
        "uniform sampler2D ourTexture;                            \n"
        "void main(){                                             \n"
        "FragColor = texture(ourTexture, oTexCoord);      \n"
        "}                                                        \0";

    init_shader_using_code(shader, vertexShaderSource, fragmentShaderSource);
}