// This file is part of LITEC, a lightweight game engine.
// Copyright (c) 2024-2025, Lightbend, Inc. and the LITEC contributors
// For the full copyright and license information, please view the LICENSE file
// that was distributed with this source code.
//
// GuiLayer.c

#include "GuiLayer.h"
#include "Logger.h"

#include <stdlib.h>
#include <stdio.h>

#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif
#include <GLFW/glfw3.h>

#include "nuklear.h"


#define GUI_PADDING            6.0f
#define GUI_TOOLBAR_HEIGHT    40.0f
#define GUI_DEBUG_WIDTH      300.0f
#define GUI_DEBUG_HEIGHT     150.0f


static int s_showGui = 1;
static int s_showGrid = 1;
static int s_showStats = 1;
static int s_editorMode = 1;


/*
    Tässä vaiheessa GUI pidetään tarkoituksella kevyenä.

    Tarkoitus:
        - yläreunaan pieni toolbar
        - vasempaan alakulmaan pieni debug-paneeli
        - keskialue jää vapaaksi renderer-testille

    Näin kolmio voidaan piirtää ensin OpenGL:llä ja GUI sen jälkeen.
    Kolmio ei jää isojen Nuklear-paneelien taakse piiloon.
*/


static void GuiLayer_OnAttach(Layer* layer)
{
    if (layer == NULL)
    {
        return;
    }

    GuiLayer* guiLayer = (GuiLayer*)layer;

    if (guiLayer->window == NULL)
    {
        print_error("GuiLayer attach failed: GLFWwindow is NULL");
        return;
    }

    if (!NuklearBackend_Init(&guiLayer->backend, guiLayer->window))
    {
        print_error("GuiLayer attach failed: NuklearBackend initialization failed");
        return;
    }

    print_info("GuiLayer attached");
}


static void GuiLayer_OnDetach(Layer* layer)
{
    if (layer == NULL)
    {
        return;
    }

    GuiLayer* guiLayer = (GuiLayer*)layer;

    NuklearBackend_Shutdown(&guiLayer->backend);

    print_info("GuiLayer detached");
}


static void GuiLayer_DrawToolbar(struct nk_context* ctx, float x, float y, float w, float h)
{
    nk_flags flags =
        NK_WINDOW_BORDER |
        NK_WINDOW_NO_SCROLLBAR;

    if (nk_begin(ctx, "Toolbar", nk_rect(x, y, w, h), flags))
    {
        nk_layout_row_dynamic(ctx, 28, 8);

        if (nk_button_label(ctx, "New"))
        {
            print_info("Toolbar: New clicked");
        }

        if (nk_button_label(ctx, "Open"))
        {
            print_info("Toolbar: Open clicked");
        }

        if (nk_button_label(ctx, "Save"))
        {
            print_info("Toolbar: Save clicked");
        }

        if (nk_button_label(ctx, "Play"))
        {
            s_editorMode = 0;
            print_info("Toolbar: Play clicked");
        }

        if (nk_button_label(ctx, "Pause"))
        {
            print_info("Toolbar: Pause clicked");
        }

        if (nk_button_label(ctx, "Stop"))
        {
            s_editorMode = 1;
            print_info("Toolbar: Stop clicked");
        }

        nk_checkbox_label(ctx, "Grid", &s_showGrid);
        nk_checkbox_label(ctx, "Stats", &s_showStats);
    }

    nk_end(ctx);
}


static void GuiLayer_DrawDebugPanel(struct nk_context* ctx, float x, float y, float w, float h)
{
    nk_flags flags =
        NK_WINDOW_BORDER |
        NK_WINDOW_TITLE |
        NK_WINDOW_NO_SCROLLBAR |
        NK_WINDOW_MOVABLE;

    if (nk_begin(ctx, "Debug", nk_rect(x, y, w, h), flags))
    {
        nk_layout_row_dynamic(ctx, 22, 1);
        nk_label(ctx, "Litec renderer test", NK_TEXT_LEFT);

        nk_layout_row_dynamic(ctx, 22, 2);
        nk_label(ctx, "Mode:", NK_TEXT_LEFT);
        nk_label(ctx, s_editorMode ? "Editor" : "Play", NK_TEXT_LEFT);

        nk_label(ctx, "Grid:", NK_TEXT_LEFT);
        nk_label(ctx, s_showGrid ? "On" : "Off", NK_TEXT_LEFT);

        nk_label(ctx, "Stats:", NK_TEXT_LEFT);
        nk_label(ctx, s_showStats ? "On" : "Off", NK_TEXT_LEFT);

        nk_layout_row_dynamic(ctx, 8, 1);
        nk_spacing(ctx, 1);

        nk_layout_row_dynamic(ctx, 24, 1);
        nk_label(ctx, "Triangle should be visible behind GUI.", NK_TEXT_LEFT);
    }

    nk_end(ctx);
}


static void GuiLayer_DrawSimpleEditorLayout(struct nk_context* ctx, int windowWidth, int windowHeight)
{
    if (ctx == NULL)
    {
        return;
    }

    float pad = GUI_PADDING;
    float toolbarH = GUI_TOOLBAR_HEIGHT;

    float fullW = (float)windowWidth;
    float fullH = (float)windowHeight;

    if (fullW < 640.0f)
    {
        fullW = 640.0f;
    }

    if (fullH < 360.0f)
    {
        fullH = 360.0f;
    }

    float toolbarX = pad;
    float toolbarY = pad;
    float toolbarW = fullW - (pad * 2.0f);

    float debugX = pad;
    float debugY = fullH - GUI_DEBUG_HEIGHT - pad;
    float debugW = GUI_DEBUG_WIDTH;
    float debugH = GUI_DEBUG_HEIGHT;

    GuiLayer_DrawToolbar(ctx, toolbarX, toolbarY, toolbarW, toolbarH);

    if (s_showStats)
    {
        GuiLayer_DrawDebugPanel(ctx, debugX, debugY, debugW, debugH);
    }
}


static void GuiLayer_OnUpdate(Layer* layer, float deltaTime)
{
    (void)deltaTime;

    if (layer == NULL)
    {
        return;
    }

    static int printed = 0;

    if (!printed)
    {
        print_info("GuiLayer update running");
        printed = 1;
    }

    GuiLayer* guiLayer = (GuiLayer*)layer;

    if (!guiLayer->backend.initialized)
    {
        return;
    }

    if (!s_showGui)
    {
        return;
    }

    int windowWidth = 1280;
    int windowHeight = 720;

    if (guiLayer->window != NULL)
    {
        glfwGetWindowSize(guiLayer->window, &windowWidth, &windowHeight);
    }

    NuklearBackend_BeginFrame(&guiLayer->backend);

    struct nk_context* ctx = NuklearBackend_GetContext(&guiLayer->backend);

    if (ctx != NULL)
    {
        GuiLayer_DrawSimpleEditorLayout(ctx, windowWidth, windowHeight);
    }

    NuklearBackend_EndFrame(&guiLayer->backend);
}


static void GuiLayer_OnEvent(Layer* layer, Event* event)
{
    (void)layer;

    if (event == NULL)
    {
        return;
    }

    if (event->type == EVENT_MOUSE_MOVED)
    {
        /*
            Ei tulosteta mouse move -eventtiä jatkuvasti,
            koska se täyttää konsolin todella nopeasti.

            Myöhemmin:
                - jos GUI haluaa hiiren, event->handled = 1
                - jos ei halua, event kulkee seuraaville layereille
        */

        // event->handled = 1;
    }
    else if (event->type == EVENT_KEY_PRESSED)
    {
        print_info("GuiLayer received key pressed event");
    }
    else
    {
        print_info("GuiLayer received event");
    }
}


Layer* GuiLayer_Create(GLFWwindow* window)
{
    GuiLayer* guiLayer = (GuiLayer*)malloc(sizeof(GuiLayer));

    if (guiLayer == NULL)
    {
        print_error("Failed to create GuiLayer");
        return NULL;
    }

    Layer* layer = &guiLayer->base;

    guiLayer->window = window;

    guiLayer->backend.window = NULL;
    guiLayer->backend.ctx = NULL;
    guiLayer->backend.initialized = 0;

    Layer_Init(layer, "GuiLayer", LAYER_TYPE_OVERLAY);

    layer->OnAttach = GuiLayer_OnAttach;
    layer->OnDetach = GuiLayer_OnDetach;
    layer->OnUpdate = GuiLayer_OnUpdate;
    layer->OnEvent = GuiLayer_OnEvent;

    print_info("GuiLayer created");

    return layer;
}


void GuiLayer_Destroy(Layer* layer)
{
    if (layer == NULL)
    {
        return;
    }

    GuiLayer* guiLayer = (GuiLayer*)layer;

    if (layer->OnDetach != NULL)
    {
        layer->OnDetach(layer);
    }

    print_info("GuiLayer destroyed");

    free(guiLayer);
}