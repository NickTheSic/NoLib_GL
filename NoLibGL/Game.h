#pragma once
#include "RenderBatch.h"
#include <vector>

struct MyVec2
{
	float x, y;
};

struct Game
{
	RenderBatch batch;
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

#define init_game_func(name) void name(Game* game)
typedef init_game_func(FNInitGame);
init_game_func(InitGameStub)
{
	dbglog("Using Default Game Init Stub func");

	init_render_batch(game->batch, 4, 6, 10);
	init_colour_shader(game->batch.shader);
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
	start_render(game->batch);

	for (auto& pos : game->positions)
	{ 
		float y = pos.y / (game->size.y/2.f) - 1.f;
		float x = pos.x / (game->size.x/2.f) - 1.f;

		add_quad_to_render_batch(game->batch,
		{
			//   posx   posy 
				VertextData{x - 0.1f, y - 0.1f, 255,   0,   0 },
				VertextData{x + 0.1f, y - 0.1f,   0, 255,   0	},
				VertextData{x + 0.1f, y + 0.1f,   0,   0, 255 },
				VertextData{x - 0.1f, y + 0.1f, 195, 100,  25 }
		});
	}

	end_render(game->batch);
}