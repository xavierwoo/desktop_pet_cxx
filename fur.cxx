//
// Created by 吴 歆韵 on 2026/12/8.
//

#include "fur.hxx"
#include <cmath>
#include "raymath.h"

Fur::Fur(const Vector2 bp, const float body_radius, std::mt19937& r)  :
    body_position(bp), rng(r)
{
    for (int i = 0; i < hair.size(); ++i) {
        const float degree = static_cast<float>(i) * DEG2RAD;
        const Vector2 direction = {.x = std::cosf(degree), .y = std::sinf(degree)};
        std::uniform_real_distribution<float> length_dist{0.0f, 10.0f};
        constexpr float random_degree = 10 * DEG2RAD;
        std::uniform_real_distribution<float> direction_dist(-random_degree, random_degree);
        const Vector2 direction2 = Vector2Rotate(direction, direction_dist(rng));
        hair[i] = {
            Vector2Add(body_position, Vector2Scale(direction, body_radius - 1)),
            Vector2Add(body_position, Vector2Scale(direction2, body_radius + length_dist(rng)))
        };
    }
}

void Fur::draw() const {
    for (const auto [root, point] : hair) {
        constexpr Color fur_color = {0, 0, 0, 200};
        DrawLineEx(root, point, 1, fur_color);
    }
}
