#include "Shader.h"
#include "DebugLog.h"
#include "metGL.h"

void
compile_shader(unsigned int& shader, int type, const char* shaderSource)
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
init_shader_using_code(Shader& shader,
    const char* vertexShaderSource,
    const char* fragmentShaderSource)
{
    compile_shader(shader.vertex, GL_VERTEX_SHADER, vertexShaderSource);
    compile_shader(shader.fragment, GL_FRAGMENT_SHADER, fragmentShaderSource);

    shader.program = glCreateProgram();
    glAttachShader(shader.program, shader.vertex);
    glAttachShader(shader.program, shader.fragment);
    glLinkProgram(shader.program);

    // check program error
    {
        int  success;
        char infoLog[512];
        glGetProgramiv(shader.program, GL_LINK_STATUS, &success);

        if (!success)
        {
            glGetShaderInfoLog(shader.program, 512, NULL, infoLog);
            dbglog("Error linking Shader Program");
            dbglog(infoLog);
        }
    }

    glUseProgram(shader.program);

    glDeleteShader(shader.vertex);
    glDeleteShader(shader.fragment);
}

void
init_simple_shader(Shader& shader)
{
    const char* vertexShaderSource = "#version 330 core\n"
        "layout (location = 0) in vec2 aPos;\n"
        "void main()\n"
        "{\n"
        "   gl_Position = vec4(aPos.x, aPos.y, 0.0, 1.0);\n"
        "}\0";

    const char* fragmentShaderSource = "#version 330 core\n"
        "out vec4 FragColor;\n"
        "void main(){\n"
        "FragColor = vec4(0.2f, 0.5f, 0.2f, 1.0f);\n"
        "}";

    init_shader_using_code(shader, vertexShaderSource, fragmentShaderSource);
}

void 
init_colour_shader(Shader& shader)
{
    const char* vertexShaderSource = "#version 330 core   \n"
        "layout (location = 0) in vec2 aPos;              \n"
        "layout (location = 1) in vec3 aColour;           \n"
        "out vec4 oColour;                                \n"
        "void main()                                      \n"
        "{                                                \n"
        "   oColour = vec4(aColour, 1.0);             \n"
        "   gl_Position = vec4(aPos.xy, 0.0, 1.0); \n"
        "}                                                \0";

    const char* fragmentShaderSource = "#version 330 core \n"
        "out vec4 FragColor;                              \n"
        "in vec4 oColour;                                \n"
        "void main(){                                     \n"
        "FragColor = oColour;                             \n"
        "}                                                \0";

    init_shader_using_code(shader, vertexShaderSource, fragmentShaderSource);
}


void
init_texture_shader(Shader& shader)
{
    const char* vertexShaderSource = "#version 330 core   \n"
        "layout (location = 0) in vec2 aPos;              \n"
        "layout (location = 1) in vec3 aColour;           \n"
        "layout (location = 2) in vec2 aTexCoord;         \n"
        "out vec4 oColour;                                \n"
        "out vec2 oTexCoord;                                \n"
        "void main()                                      \n"
        "{                                                \n"
        "   oColour = vec4(aColour, 1.0);                 \n"
        "   oTexCoord = aTexCoord;                         \n"
        "   gl_Position = vec4(aPos.xy, 0.0, 1.0);        \n"
        "}                                                \0";

    const char* fragmentShaderSource = "#version 330 core \n"
        "out vec4 FragColor;                              \n"
        "in vec4 oColour;                                \n"
        "in vec2 oTexCoord;                                  \n"
        "uniform sampler2D ourTexture;                      \n"
        "void main(){                                     \n"
        "FragColor = texture(ourTexture, oTexCoord);      \n"
        "}                                                \0";

    init_shader_using_code(shader, vertexShaderSource, fragmentShaderSource);
}

void
init_texture_shader_og(Shader& shader)
{
    const char* vertexShaderSource = "#version 330 core   \n"
        "layout (location = 0) in vec2 aPos;              \n"
        "layout (location = 1) in vec3 aColour;           \n"
        "layout (location = 2) in vec2 aTexCoord;         \n"
        "out vec4 oColour;                                \n"
        "out vec2 oTexCoord;                                \n"
        "void main()                                      \n"
        "{                                                \n"
        "   oColour = vec4(aColour, 1.0);                 \n"
        "   oTexCoord = aPos;                         \n"
        "   gl_Position = vec4(aPos.xy, 0.0, 1.0);        \n"
        "}                                                \0";

    const char* fragmentShaderSource = "#version 330 core \n"
        "out vec4 FragColor;                              \n"
        "in vec4 oColour;                                \n"
        "in vec2 oTexCoord;                                  \n"
        "uniform sampler2D ourTexture;                      \n"
        "void main(){                                     \n"
        "FragColor = texture(ourTexture, oTexCoord);      \n"
        "}                                                \0";

    init_shader_using_code(shader, vertexShaderSource, fragmentShaderSource);
}