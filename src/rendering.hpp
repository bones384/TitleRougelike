//
// Created by mkowa on 21.06.2025.
//

#pragma once

#include "SFML/Graphics.hpp"
#include <map>
#include "constants.hpp"
#include <iostream>
#include <memory>

template<typename T>
inline bool isPowerOfTwo(T x) {
    return (x != 0) && ((x & (x - 1)) == 0);
}


class RenderVars {
    friend class AtlasDrawable;

    static std::map<size_t, sf::IntRect> m_atlasTexBounds;
public:
    static std::unique_ptr<sf::Texture> texture_atlas;

    static void CreateAtlas(const std::filesystem::path &name, int res) {
        texture_atlas = std::make_unique<sf::Texture>(name);
        auto size = texture_atlas->getSize();
        if (size.x != size.y)
            throw std::runtime_error(
                    "Error building texture atlas: " + name.filename().string() + " is not a square image!");
        if (!isPowerOfTwo(size.x))
            throw std::runtime_error("Error building texture atlas: " + name.filename().string() +
                                     " dimensions are not a power of two!");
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

    static std::unique_ptr<sf::Shader> shader;
    static sf::Clock frameClock;
    static sf::Clock programClock;

    static void Shutdown() {
        RenderVars::texture_atlas.reset();
        RenderVars::shader.reset();
    }
};

class Drawable {
public:

    virtual void draw(sf::RenderTarget &rt) = 0;

    virtual void draw(sf::RenderTarget &rt, sf::Shader &sh) = 0;

    Drawable() = default;
};


class AtlasDrawable : public Drawable {
    friend class RenderVars;

public:
    sf::Sprite sprite;

    AtlasDrawable(int tex_id) : sprite(*RenderVars::texture_atlas,RenderVars::getTexture(tex_id)),Drawable() {

    }

    virtual void draw(sf::RenderTarget &rt) override {
        rt.draw(sprite);
    }

    virtual void draw(sf::RenderTarget &rt, sf::Shader &sh) override {
        rt.draw(sprite, &sh);
    }
};

class AnimatedDrawable : public AtlasDrawable {
    friend class RenderVars;

public:
    int texcount = 0;
    sf::Clock clock;
    int tacc = 0;
    int texid_start = 0;
    int frame = 0;

    AnimatedDrawable(int tex_id_start, int texcount) : texcount(texcount), AtlasDrawable(tex_id_start) {
        texid_start = tex_id_start;
        // std::cout<<"Drawable created!\n";
        clock.restart();
    }

    void draw(sf::RenderTarget &rt) override {
        auto time = clock.restart();
        tacc += time.asMilliseconds();
        while (tacc > MILLISECONDS_PER_ANIMATION_FRAME) {
            tacc -= MILLISECONDS_PER_ANIMATION_FRAME;
            frame++;
            if (frame > texcount)
                frame = 0;
        }
        if (frame >= texcount)
            frame = 0;
        sprite.setTextureRect(RenderVars::getTexture(texid_start + frame));
        rt.draw(sprite);

    }

    void draw(sf::RenderTarget &rt, sf::Shader &sh) override {
        auto time = clock.restart();
        tacc += time.asMilliseconds();
        while (tacc > MILLISECONDS_PER_ANIMATION_FRAME) {
            tacc -= MILLISECONDS_PER_ANIMATION_FRAME;
            frame++;
            if (frame > texcount)
                frame = 0;
        }
        if (frame >= texcount)
            frame = 0;
        sprite.setTextureRect(RenderVars::getTexture(texid_start + frame));
        rt.draw(sprite, &sh);
    }
};

//(i) Not strictly needed, could be all static functions, but this is a little more convenient for now.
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

//(i) Not needed in the current drawing implementation, but still could be useful if we want to
//(i) have exact control of rendering order.
class Layer : Drawable {
    //Drawables belong on layers, layers help order rendering.
    //Odering within a layer is: Right then down
    //* Shared pointer would be better!
    std::vector<Drawable *> layerDrawables;

public:
    void addDrawableToLayer(Drawable *d) {
        layerDrawables.push_back(d);
    }

    void draw(sf::RenderTarget &rt) override {
        for (auto &x: layerDrawables) { x->draw(rt); }
    }

    void draw(sf::RenderTarget &rt, sf::Shader &sh) override {
        for (auto &x: layerDrawables) { x->draw(rt, sh); }
    }
};


