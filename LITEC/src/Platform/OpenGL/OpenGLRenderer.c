// OpenGLRenderer.c

#include "Platform/OpenGL/OpenGLRenderer.h"

#include <glad/glad.h>

#include "Logger.h"


static unsigned int s_triangleVAO = 0;
static unsigned int s_triangleVBO = 0;
static unsigned int s_triangleShader = 0;


static unsigned int OpenGLRenderer_CompileShader(unsigned int type, const char* source)
{
    unsigned int shader = glCreateShader(type);

    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);

    int success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        char infoLog[1024];
        glGetShaderInfoLog(shader, sizeof(infoLog), NULL, infoLog);

        if (type == GL_VERTEX_SHADER)
        {
            print_error("Vertex shader compilation failed");
        }
        else if (type == GL_FRAGMENT_SHADER)
        {
            print_error("Fragment shader compilation failed");
        }
        else
        {
            print_error("Shader compilation failed");
        }

        print_error(infoLog);

        glDeleteShader(shader);
        return 0;
    }

    return shader;
}


static unsigned int OpenGLRenderer_CreateShaderProgram(const char* vertexSource, const char* fragmentSource)
{
    unsigned int vertexShader = OpenGLRenderer_CompileShader(GL_VERTEX_SHADER, vertexSource);
    unsigned int fragmentShader = OpenGLRenderer_CompileShader(GL_FRAGMENT_SHADER, fragmentSource);

    if (vertexShader == 0 || fragmentShader == 0)
    {
        if (vertexShader != 0)
        {
            glDeleteShader(vertexShader);
        }

        if (fragmentShader != 0)
        {
            glDeleteShader(fragmentShader);
        }

        return 0;
    }

    unsigned int program = glCreateProgram();

    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    int success = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &success);

    if (!success)
    {
        char infoLog[1024];
        glGetProgramInfoLog(program, sizeof(infoLog), NULL, infoLog);

        print_error("Shader program linking failed");
        print_error(infoLog);

        glDeleteProgram(program);
        program = 0;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return program;
}


void OpenGLRenderer_Init(void)
{
    print_info("OpenGLRenderer initialized");

    const char* vertexShaderSource =
        "#version 330 core\n"
        "layout (location = 0) in vec3 a_Position;\n"
        "\n"
        "void main()\n"
        "{\n"
        "    gl_Position = vec4(a_Position, 1.0);\n"
        "}\n";

    const char* fragmentShaderSource =
        "#version 330 core\n"
        "out vec4 FragColor;\n"
        "\n"
        "void main()\n"
        "{\n"
        "    FragColor = vec4(1.0, 0.35, 0.15, 1.0);\n"
        "}\n";

    s_triangleShader = OpenGLRenderer_CreateShaderProgram(vertexShaderSource, fragmentShaderSource);

    if (s_triangleShader == 0)
    {
        print_error("Failed to create triangle shader");
        return;
    }

    float vertices[] =
    {
        // x      y      z
        -0.5f,  -0.5f,  0.0f,
         0.5f,  -0.5f,  0.0f,
         0.0f,   0.5f,  0.0f
    };

    glGenVertexArrays(1, &s_triangleVAO);
    glGenBuffers(1, &s_triangleVBO);

    glBindVertexArray(s_triangleVAO);

    glBindBuffer(GL_ARRAY_BUFFER, s_triangleVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        (void*)0
    );

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    print_info("Triangle resources created");
}


void OpenGLRenderer_BeginFrame(void)
{
    /*
        Tänne myöhemmin voidaan lisätä OpenGL frame setup.
        Esimerkiksi:
        - viewportin päivitys
        - frame-kohtaisten tilastojen nollaus
        - render state setup
    */
}


void OpenGLRenderer_Clear(float r, float g, float b, float a)
{
    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT);
}


void OpenGLRenderer_Render(void)
{
    if (s_triangleShader == 0 || s_triangleVAO == 0)
    {
        return;
    }

    glUseProgram(s_triangleShader);
    glBindVertexArray(s_triangleVAO);

    glDrawArrays(GL_TRIANGLES, 0, 3);

    glBindVertexArray(0);
    glUseProgram(0);
}


void OpenGLRenderer_EndFrame(void)
{
    /*
        Tänne myöhemmin voidaan lisätä frame cleanup.
    */
}


void OpenGLRenderer_Shutdown(void)
{
    print_info("OpenGLRenderer shutdown");

    if (s_triangleVBO != 0)
    {
        glDeleteBuffers(1, &s_triangleVBO);
        s_triangleVBO = 0;
    }

    if (s_triangleVAO != 0)
    {
        glDeleteVertexArrays(1, &s_triangleVAO);
        s_triangleVAO = 0;
    }

    if (s_triangleShader != 0)
    {
        glDeleteProgram(s_triangleShader);
        s_triangleShader = 0;
    }
}