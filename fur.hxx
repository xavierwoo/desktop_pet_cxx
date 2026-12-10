//
// Created by 吴 歆韵 on 2026/12/8.
//

#ifndef DESKTOP_PET_CXX_FUR_HXX
#define DESKTOP_PET_CXX_FUR_HXX

#include "raylib.h"
#include <array>
#include <random>

class Fur {
    Vector2 body_position;
    static constexpr int HAIR_NUM = 360;
    std::array<Vector2, HAIR_NUM> hair_root{};
    std::array<Vector2, HAIR_NUM> hair_point_base{};
    std::array<Vector2, HAIR_NUM> hair_point{};
    std::array<Vector2, HAIR_NUM> hair_force{};
    std::mt19937& rng;
public:
    explicit Fur(Vector2, float, std::mt19937&);
    ~Fur() = default;

    void update();
    void draw() const;

    void add_pull_force(float, float, Vector2);
    void add_twist_force(float, float, float, bool);
};

#endif //DESKTOP_PET_CXX_FUR_HXX
