#include "Game.h"


void render_positions(RenderBatch& batch, const MyVec2& pos)
{
    if (batch.vertices.size() >= 16 || batch.indices.size() >= 12)
    {
        end_render_batch(batch);
    }
    
    float x = pos.x;
    float y = pos.y;
    //indice offset
    unsigned int io = batch.vertices.size()/2;
    batch.vertices.insert(batch.vertices.end(), {
                              x - 0.1f, y - 0.1f,
                              x + 0.1f, y - 0.1f,
                              x + 0.1f, y + 0.1f,
                              x - 0.1f, y + 0.1f
                          });
    
    batch.indices.insert(batch.indices.end(), {0 + io,1 + io,2 + io,2 + io,3 + io,0 + io});
    
    glBindBuffer(GL_ARRAY_BUFFER, batch.vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(float) * batch.vertices.size(), batch.vertices.data());
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, batch.ebo);
    glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, sizeof(unsigned int) * batch.indices.size(), batch.indices.data());
}

void add_position(MyGame* game, float _x, float _y)
{
    float x = _x/(game->w/2)-1;
    float y = _y/(game->h/2)-1;
    
    game->Positions.push_back({x,y});
}

void add_quad_to_batch(MyGame* game, float _x, float _y)
{
    float x = _x/(game->w/2)-1;
    float y = _y/(game->h/2)-1;
    
    //indice offset
    unsigned int io = game->batch.vertices.size()/2;
    game->batch.vertices.insert(game->batch.vertices.end(), {
                                    x - 0.1f, y - 0.1f,
                                    x + 0.1f, y - 0.1f,
                                    x + 0.1f, y + 0.1f,
                                    x - 0.1f, y + 0.1f
                                });
    
    game->batch.indices.insert(game->batch.indices.end(), {0 + io,1 + io,2 + io,2 + io,3 + io,0 + io});
    
    glBindVertexArray(game->batch.vao);
    glBindBuffer(GL_ARRAY_BUFFER, game->batch.vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(float) * game->batch.vertices.size(), game->batch.vertices.data());
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, game->batch.ebo);
    glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, sizeof(unsigned int) * game->batch.indices.size(), game->batch.indices.data());
}

void add_mesh_to_game(MyGame* game, float _x, float _y)
{
    float x = _x/(game->w/2)-1;
    float y = _y/(game->h/2)-1;
    
    game->meshes.push_back({});
    
    Mesh& m = game->meshes.at(game->meshes.size()-1);
    
    m.vertices = {
        x-0.1f, y-0.1f,
        x+0.1f, y-0.1f,
        x+0.1f, y+0.1f,
        x-0.1f, y+0.1f
    };
    
    m.indices = {
        0,1,2,2,3,0
    };
    
    init_mesh(m);
}
