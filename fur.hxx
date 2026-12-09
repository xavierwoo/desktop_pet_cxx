//
// Created by 吴 歆韵 on 2026/12/8.
//

#ifndef DESKTOP_PET_CXX_FUR_HXX
#define DESKTOP_PET_CXX_FUR_HXX

#include "raylib.h"
#include <array>
#include <utility>
#include <random>

class Fur {
    Vector2 body_position;
    std::array<std::pair<Vector2, Vector2>, 360> hair{};
    std::mt19937& rng;
public:
    explicit Fur(Vector2, float, std::mt19937&);
    ~Fur() = default;

    // void update();
    void draw() const;
};

#endif //DESKTOP_PET_CXX_FUR_HXX
