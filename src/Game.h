/* date = April 4th 2022 7:32 pm */

#ifndef _GAME_H
#define _GAME_H

struct MyVec2
{
    float x, y;
};

struct MyGame
{
    float w, h;
    RenderBatch batch;
    std::vector<MyVec2> Positions;
    std::vector<Mesh> meshes;
};

void update_and_render(MyGame*);

typedef void (PFN_GameUpdateAndRender) (MyGame*);

void add_position(MyGame*, float, float);

#endif //_GAME_H
