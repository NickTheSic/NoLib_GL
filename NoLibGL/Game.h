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

	init_render_batch(game->batch, 4, 6, 100);
	init_texture_shader(game->batch.shader);

	GLint worldSizeLoc = glGetUniformLocation(game->batch.shader.program, "u_WorldSize");
	if (worldSizeLoc != GL_INVALID_VALUE)
	{
		float size[2] = { game->size.x, game->size.y };
		glUniform2fv(worldSizeLoc, 1, size);
	}

	load_texture(game->texture, "img1.jpg");
}

#define update_game_func(name) void name(Game* game, float deltaTime)
typedef update_game_func(FNUpdateGame);
update_game_func(UpdateGameStub)
{
	static bool notify;
	if (notify == false)
	{
		dbglog("Using Update function stub");
		notify = true;
	}
}

#define render_game_func(name) void name(Game* game)
typedef render_game_func(FNRenderGame);
render_game_func(RenderGameStub)
{
	static bool notify;
	if (notify == false)
	{
		dbglog("Using draw function stub");
		notify = true;
	}

	start_render(game->batch);
	glBindTexture(GL_TEXTURE_2D, game->texture.id);

	//for (auto& pos : game->positions)
	{ 
		float divisor = max(game->texture.height, game->texture.width);
		float other = min(game->texture.height, game->texture.width);

		float y = game->texture.height;
		float x = game->texture.width ;
		do_once(dbgval(x));
		do_once(dbgval(y));

		add_quad_to_render_batch(game->batch,
		{
			//              posx  posy      xtex ytex  r    g    b 
				VertextData{  -x, -y,    0.f, 0.f, 255,   0,   0 }, //lower left
				VertextData{  x,  -y,    1.f, 0.f,   0, 255,   0 }, //lower right
				VertextData{  x,  y,   1.f, 1.f,   0,   0, 255 }, //upper right
				VertextData{  -x, y,   0.f, 1.f, 200, 200,  200 }  //upper left
		});
	}

	end_render(game->batch);
}