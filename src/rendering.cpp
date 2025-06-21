//
// Created by mkowa on 21.06.2025.
//

#include "rendering.hpp"

Grid *Grid::instance = nullptr;

Grid *Grid::getInstance() {
    if (instance == nullptr) {
        instance = new Grid(ATLAS_TEXTURE_RESOLUTION);//(RENDER_TEXTURE_SIZE, RENDER_TEXTURE_SIZE, ATLAS_TEXTURE_RESOLUTION);
    }
    return instance;
}

sf::Texture TextureAtlas::texture_atlas;
std::map<size_t, sf::IntRect> TextureAtlas::m_atlasTexBounds;
sf::Clock TextureAtlas::frameClock;
sf::Clock TextureAtlas::programClock;
sf::Shader TextureAtlas::shader;


