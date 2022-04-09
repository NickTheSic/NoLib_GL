#pragma once
#include "Game.h"
#include "Renderer.h"
#include "metGL.h"

RenderBatch basic_batch;

void InitGame()
{
    init_render_batch(basic_batch);
    init_simple_shader(basic_batch.shader);
}

void UpdateGame()
{

}


void RenderGame()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    start_render(basic_batch);


    

    end_render(basic_batch);
}
