#pragma once
#include "RenderBatch.h"

struct Game
{
	RenderBatch batch;
};

#define init_game_func(name) void name(Game* game)
typedef init_game_func(FNInitGame);
init_game_func(InitGameStub)
{
	dbglog("Using Default Game Init Stub func");

	init_render_batch(game->batch, 20 * sizeof(VertextData), 6 * sizeof(unsigned int));
	init_colour_shader(game->batch.shader);

	add_quad_to_render_batch(game->batch, 
	{
	//   posx   posy 
		VertextData{-0.5f, -0.5f, 255,   0,   0 },
		VertextData{ 0.5f, -0.5f,   0, 255,   0	},
		VertextData{ 0.5f,  0.5f,   0,   0, 255 },
		VertextData{-0.5f,  0.5f, 195, 100,  25 }
	});

	////  coordx coordy
	//	 0.0f, 0.0f,
	//	1.0f,  0.0f,
	//	1.0f,  1.0f,
	//	 0.0f, 1.0f
}

#define update_game_func(name) void name(Game* game)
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

	simple_render_batch(game->batch);
}