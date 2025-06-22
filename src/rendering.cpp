//
// Created by mkowa on 21.06.2025.
//

#include "rendering.hpp"

Grid *Grid::instance = nullptr;

Grid *Grid::getInstance() {
    if (instance == nullptr) {
        instance = new Grid(
                ATLAS_TEXTURE_RESOLUTION);//(RENDER_TEXTURE_SIZE, RENDER_TEXTURE_SIZE, ATLAS_TEXTURE_RESOLUTION);
    }
    return instance;
}

std::unique_ptr<sf::Texture> RenderVars::texture_atlas;
std::map<size_t, sf::IntRect> RenderVars::m_atlasTexBounds;
sf::Clock RenderVars::frameClock;
sf::Clock RenderVars::programClock;
std::unique_ptr<sf::Shader> RenderVars::shader = std::make_unique<sf::Shader>();


