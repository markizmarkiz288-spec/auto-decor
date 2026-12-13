#pragma once
#include <array>

// Add or tweak themes here. The popup builds its buttons from this list.
struct Rgb { int r, g, b; };

struct Theme {
    const char* name;
    Rgb bg;       // background channel (1000)
    Rgb ground;   // ground channels (1001 / 1009)
    Rgb accent;   // pulse colour, line colour
    bool shake;   // add a screen shake (if the "shake" setting is on)
};

inline constexpr std::array<Theme, 8> THEMES = {{
    {"Hell",       {40,  0,   0},   {70,  0,   0},   {255, 60,  0},   true },
    {"Futuristic", {5,   15,  35},  {10,  30,  70},  {0,   200, 255}, false},
    {"Neon",       {10,  0,   25},  {30,  0,   60},  {255, 0,   200}, false},
    {"Heaven",     {170, 215, 255}, {230, 240, 255}, {255, 240, 160}, false},
    {"Void",       {0,   0,   0},   {12,  12,  18},  {120, 60,  200}, true },
    {"Retro",      {60,  20,  90},  {255, 120, 60},  {255, 200, 0},   false},
    {"Toxic",      {5,   30,  5},   {20,  60,  10},  {130, 255, 0},   true },
    {"Sunset",     {255, 110, 60},  {120, 40,  70},  {255, 210, 120}, false},
}};
