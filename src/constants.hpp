//
// Created by mkowa on 21.06.2025.
//
#include <string>

#pragma once

inline constexpr int ACTION_COST = 10;
inline constexpr float PAN_SPEED = 250;
inline constexpr unsigned RENDER_TEXTURE_SIZE = 1024;
inline constexpr int ATLAS_TEXTURE_RESOLUTION = 16;
inline constexpr unsigned TEXTURE_SCALE = 1;
inline constexpr float INITIAL_ZOOM_FACTOR = 0.2;
inline constexpr int LAYER_COUNT = 2;
inline constexpr int STATIC_LAYER = 0;
inline constexpr int ENTITY_LAYER = 1;
inline constexpr int MILLISECONDS_PER_ANIMATION_FRAME = 250;
inline constexpr int MILLISECONDS_PER_TURN = 200;

inline constexpr std::string ATLAS_FILENAME = "atlas2.png";
inline constexpr std::string FRAGMENT_SHADER_FILENAME = "crt.fs";
inline constexpr std::string TGUI_THEME_NAME = "Black";

inline constexpr int TEXTURE_PLAYER = 0;
inline constexpr int TEXTURE_FLOOR = 1;
inline constexpr int TEXTURE_TAX = 3;
inline constexpr int TEXTURE_JOB = 4;
inline constexpr int TEXTURE_CARROT = 6;
inline constexpr int TEXTURE_BOX = 7;
inline constexpr int TEXTURE_FISH = 8;

inline constexpr int TEXTURE_SCONCE = 12;
inline constexpr int TEXTURE_DOOR_HOR = 16;
inline constexpr int TEXTURE_DOOR_VERT = 18;
inline constexpr int TEXTURE_WALL = 20;
inline constexpr int TEXTURE_STAIR_DOWN = 21;
inline constexpr int TEXTURE_STAIR_UP = 22;
