// LitecRenderer.c

#include "LitecRenderer.h"
#include "Platform/OpenGL/OpenGLRenderer.h"
#include "Logger.h"

static LitecRendererBackend s_backend = LITEC_RENDERER_BACKEND_NONE;
static int s_initialized = 0;


int LitecRenderer_Init(LitecRendererBackend backend)
{
    if (s_initialized)
    {
        print_info("LitecRenderer already initialized");
        return 1;
    }

    if (backend == LITEC_RENDERER_BACKEND_NONE)
    {
        print_error("LitecRenderer_Init failed: backend is NONE");
        return 0;
    }

    switch (backend)
    {
    case LITEC_RENDERER_BACKEND_OPENGL:
    {
        OpenGLRenderer_Init();
        break;
    }

    default:
    {
        print_error("LitecRenderer_Init failed: unsupported renderer backend");
        return 0;
    }
    }

    s_backend = backend;
    s_initialized = 1;

    print_info("LitecRenderer initialized");

    return 1;
}


void LitecRenderer_Shutdown(void)
{
    if (!s_initialized)
    {
        return;
    }

    switch (s_backend)
    {
    case LITEC_RENDERER_BACKEND_OPENGL:
    {
        OpenGLRenderer_Shutdown();
        break;
    }

    case LITEC_RENDERER_BACKEND_NONE:
    default:
    {
        break;
    }
    }

    s_backend = LITEC_RENDERER_BACKEND_NONE;
    s_initialized = 0;

    print_info("LitecRenderer shutdown");
}


void LitecRenderer_BeginFrame(void)
{
    if (!s_initialized)
    {
        return;
    }

    switch (s_backend)
    {
    case LITEC_RENDERER_BACKEND_OPENGL:
    {
        OpenGLRenderer_BeginFrame();
        break;
    }

    case LITEC_RENDERER_BACKEND_NONE:
    default:
    {
        break;
    }
    }
}


void LitecRenderer_Clear(float r, float g, float b, float a)
{
    if (!s_initialized)
    {
        return;
    }

    switch (s_backend)
    {
    case LITEC_RENDERER_BACKEND_OPENGL:
    {
        OpenGLRenderer_Clear(r, g, b, a);
        break;
    }

    case LITEC_RENDERER_BACKEND_NONE:
    default:
    {
        break;
    }
    }
}


void LitecRenderer_Render(void)
{
    if (!s_initialized)
    {
        return;
    }

    /*
        Tämä on rendererin yleinen render-kutsu.

        LITEC_Render() kutsuu tätä kerran framessa clearin jälkeen
        ja ennen GUI-layerien piirtämistä.

        Tällä hetkellä tämä piirtää OpenGL-backendin testikolmion.
        Myöhemmin tähän voidaan ohjata oikea scene renderer.
    */
    switch (s_backend)
    {
    case LITEC_RENDERER_BACKEND_OPENGL:
    {
        OpenGLRenderer_Render();
        break;
    }

    case LITEC_RENDERER_BACKEND_NONE:
    default:
    {
        break;
    }
    }
}


void LitecRenderer_EndFrame(void)
{
    if (!s_initialized)
    {
        return;
    }

    switch (s_backend)
    {
    case LITEC_RENDERER_BACKEND_OPENGL:
    {
        OpenGLRenderer_EndFrame();
        break;
    }

    case LITEC_RENDERER_BACKEND_NONE:
    default:
    {
        break;
    }
    }
}


LitecRendererBackend LitecRenderer_GetBackend(void)
{
    return s_backend;
}


int LitecRenderer_IsInitialized(void)
{
    return s_initialized;
}