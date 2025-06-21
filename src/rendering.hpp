//
// Created by mkowa on 21.06.2025.
//

#pragma once
#include "SFML/Graphics.hpp"
#include <map>
#include "constants.hpp"



template<typename T>
inline bool isPowerOfTwo(T x) {
    return (x != 0) && ((x & (x - 1)) == 0);
}

class Drawable {
public:
        bool visible = false;
    virtual void draw(sf::RenderTarget &rt) = 0;
    virtual void draw(sf::RenderTarget &rt, sf::Shader &sh) = 0;
};





class TextureAtlas {
    friend class AtlasDrawable;

    static std::map<size_t, sf::IntRect> m_atlasTexBounds;
public:
    static sf::Texture texture_atlas;

    static void CreateAtlas(const std::filesystem::path &name, int res) {
        texture_atlas = sf::Texture(name);
        auto size = texture_atlas.getSize();
        if (size.x != size.y)
            throw std::runtime_error("Error building texture atlas: " + name.filename().string() + " is not a square image!");
        if (!isPowerOfTwo(size.x))
            throw std::runtime_error("Error building texture atlas: " + name.filename().string() + " dimensions are not a power of two!");
        if (size.x % res != 0)
            throw std::runtime_error("Error building texture atlas: " + name.filename().string() +
                                     " remainder when dividing atlas resolution by texture resolution!");
        size_t i = 0;
        for (int y = 0; y < size.x; y += res) {
            for (int x = 0; x < size.x; x += res, i++) {
                m_atlasTexBounds[i] = sf::IntRect({x, y}, {res, res});
            }
        }
    };

    static sf::IntRect getTexture(unsigned id) {
        return m_atlasTexBounds.at(id);
    }

    static sf::Shader shader;
    static sf::Clock frameClock;
    static sf::Clock programClock;

};



class AtlasDrawable : public Drawable {
    friend class TextureAtlas;

public:
    sf::Sprite sprite;

    AtlasDrawable(int tex_id) : sprite(TextureAtlas::texture_atlas, TextureAtlas::getTexture(tex_id)) {}

    void draw(sf::RenderTarget &rt) override {
        rt.draw(sprite);
    }
    void draw(sf::RenderTarget &rt, sf::Shader &sh) override {
        rt.draw(sprite,&sh);
    }
};

class AnimatedDrawable : public AtlasDrawable
{
    friend class TextureAtlas;
public:
    int texcount = 0;
    sf::Clock clock;
    int tacc = 0;
    int texid_start = 0;
    int frame = 0;
    AnimatedDrawable( int tex_id_start, int texcount) :texcount(texcount), AtlasDrawable(tex_id_start)
    {
        texid_start = tex_id_start;
    }
    void draw(sf::RenderTarget &rt) override {
        auto time = clock.restart();
        tacc += time.asMilliseconds();
        while(tacc>MILLISECONDS_PER_ANIMATION_FRAME)
        {
            tacc -=MILLISECONDS_PER_ANIMATION_FRAME;
            frame++;
            if(frame>texcount)
                frame=0;
        }
        if(frame>=texcount)
            frame=0;
        sprite.setTextureRect(TextureAtlas::getTexture(texid_start+frame));
        rt.draw(sprite);

    }
    void draw(sf::RenderTarget &rt, sf::Shader &sh) override {
        auto time = clock.restart();
        tacc += time.asMilliseconds();
        while(tacc>MILLISECONDS_PER_ANIMATION_FRAME)
        {
            tacc -=MILLISECONDS_PER_ANIMATION_FRAME;
            frame++;
            if(frame>=texcount)
                frame=0;
        }
        if(frame>=texcount)
            frame=0;
        sprite.setTextureRect(TextureAtlas::getTexture(texid_start+frame));
        rt.draw(sprite,&sh);
    }
};
class Grid {
    //int dx, dy; // 1024, 1024
    int tile_size;

    Grid(int ts) : tile_size(ts) {

    }

    static Grid *instance;
public:
    sf::Vector2f getPos(int x, int y) {
        sf::Vector2f pos;
        pos.y = y * tile_size * TEXTURE_SCALE;
        pos.x = x * tile_size * TEXTURE_SCALE;
        return pos;
    }

    sf::Vector2f getPos(sf::Vector2i posin) {
        sf::Vector2f pos;
        pos.y = posin.y * tile_size * TEXTURE_SCALE;
        pos.x = posin.x * tile_size * TEXTURE_SCALE;
        return pos;
    }

    Grid(Grid &other) = delete;

    void operator=(const Grid &) = delete;

    static Grid *getInstance();
};
class Layer : Drawable {
    //Drawables belong on layers, layers help order rendering.
    //Odering within a layer is: Right then down
    std::vector<Drawable *> layerDrawables;

public:
    void addDrawableToLayer(Drawable *d) {
        layerDrawables.push_back(d);
    }

    void draw(sf::RenderTarget &rt) override {
        for (auto &x: layerDrawables) { x->draw(rt); }
    }
    void draw(sf::RenderTarget &rt, sf::Shader &sh) override {
        for (auto &x: layerDrawables) { x->draw(rt,sh); }
    }
};
class PlayerSprite : public Drawable {
    sf::Vector2i pos;
    AtlasDrawable sprite;
public:
    void moveTo(sf::Vector2i new_pos) {
        if (new_pos.x >= 0) pos.x = new_pos.x;
        if (new_pos.y >= 0) pos.y = new_pos.y;
    }

    AtlasDrawable *getSprite() {
        return &sprite;
    }

    sf::Vector2i getPos() {
        return pos;
    }

    void draw(sf::RenderTarget &rt) {
        sprite.sprite.setPosition(Grid::getInstance()->getPos(pos.x, pos.y));
        sprite.draw(rt);
    }
    void draw(sf::RenderTarget &rt, sf::Shader &sh) override {
        sprite.sprite.setPosition(Grid::getInstance()->getPos(pos.x, pos.y));
        sprite.draw(rt,sh);
    }

    PlayerSprite(sf::Vector2i player_pos, int id) : pos(player_pos), sprite(id) {
        sprite.sprite.setScale({TEXTURE_SCALE, TEXTURE_SCALE});
        visible=true;
    }
};

