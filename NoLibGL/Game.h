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

	init_render_batch(game->batch, 45 * sizeof(float), 6 * sizeof(unsigned int));
	init_colour_shader(game->batch.shader);

	add_quad_to_render_batch(game->batch, 
	{
	//   posx   posy 
		-0.5f, -0.5f, 
		 0.5f, -0.5f, 
		 0.5f,  0.5f, 
		-0.5f,  0.5f
	},
	{
		1.f, 0.f, 0.f,
		0.f, 1.f, 0.0f,
		0.0f, 0.0f, 1.0f,
		0.3f, 0.5f, 0.9f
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