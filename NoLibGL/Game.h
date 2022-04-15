#pragma once
#include "Debug.h"
#include "RenderBatch.h"
#include "Texture.h"
#include <vector>

struct MyVec2
{
	float x, y;
};

struct Game
{
	RenderBatch batch;
	Texture texture;
	MyVec2 size;
	std::vector<MyVec2> positions;
};

void add_render_position(Game* game, float x, float y) 
{
	game->positions.push_back({x,y});
}

void free_game(Game* game)
{
	free_render_batch(game->batch);
}

#define init_game_func(name) void name(Game* game, HWND window)
typedef init_game_func(FNInitGame);
init_game_func(InitGameStub)
{
	dbglog("Using Default Game Init Stub func");

	init_render_batch(game->batch, 100);
	init_texture_shader(game->batch.shader);

	GLint worldSizeLoc = glGetUniformLocation(game->batch.shader.program, "u_WorldSize");
	if (worldSizeLoc != -1){
		glUniform2fv(worldSizeLoc, 1, &game->size.x);
	}

	load_texture(game->texture, "img1.jpg");
}

#define update_game_func(name) void name(Game* game, float deltaTime)
typedef update_game_func(FNUpdateGame);
update_game_func(UpdateGameStub)
{
	do_once(dbglog("Using Update function stub"));
}

#define render_game_func(name) void name(Game* game)
typedef render_game_func(FNRenderGame);
render_game_func(RenderGameStub)
{
	do_once(dbglog("Using draw function stub"));

	start_render(game->batch);
	glBindTexture(GL_TEXTURE_2D, game->texture.id);

	for (auto& pos : game->positions)
	{ 
		float y = pos.y / (game->size.y/2.f) - 1.f;
		float x = pos.x / (game->size.x/2.f) - 1.f;

		add_quad_to_render_batch(game->batch,
		{
			//              posx  posy      xtex ytex  r    g    b 
				VertextData{ x-0.1f, y-0.1f,    0.f, 0.f, 255,   0,   0 }, //lower left
				VertextData{ x+0.1f, y-0.1f,    1.f, 0.f,   0, 255,   0 }, //lower right
				VertextData{ x+0.1f, y+0.1f,   1.f, 1.f,   0,   0, 255 }, //upper right
				VertextData{ x-0.1f, y+0.1f,   0.f, 1.f, 200, 200,  200 }  //upper left
		});
	}

	end_render(game->batch);
}


#include <sstream>

global_variable float fpsTime = 0.0f;
global_variable int frameCount = 0;

void ShowFPS(HWND window, Game* game, float delta)
{
	fpsTime += delta;
	if (fpsTime > 1)
	{
		double fps = double(frameCount) / fpsTime;
		double msPerFrame = 1000.0 / fps;

		std::ostringstream ostream;
		ostream.precision(2);
		ostream << std::fixed <<
			"NoLibGL " <<
			"FPS: " << fps <<
			" Frame Time: " << msPerFrame << "ms";

		SetWindowTextA(window, ostream.str().c_str());

		fpsTime = 0.0f;
		frameCount = 0;
	}
	frameCount++;
}

