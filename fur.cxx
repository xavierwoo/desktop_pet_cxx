//
// Created by 吴 歆韵 on 2026/12/8.
//

#include "fur.hxx"
#include <cmath>
#include <algorithm>
#include "raymath.h"

Fur::Fur(const Vector2 bp, const float body_radius, std::mt19937& r)  :
    body_position(bp), rng(r)
{
    for (int i = 0; i < HAIR_NUM; ++i) {
        const float degree = static_cast<float>(i) * (360.0f / HAIR_NUM) * DEG2RAD;
        const Vector2 direction = {.x = std::cosf(degree), .y = std::sinf(degree)};
        std::uniform_real_distribution<float> length_dist{0.0f, 10.0f};
        constexpr float random_degree = 10 * DEG2RAD;
        std::uniform_real_distribution<float> direction_dist(-random_degree, random_degree);
        const Vector2 direction2 = Vector2Rotate(direction, direction_dist(rng));
        hair_root[i] = Vector2Add(body_position, Vector2Scale(direction, body_radius - 1));
        hair_point_base[i] = Vector2Add(body_position, Vector2Scale(direction2, body_radius + length_dist(rng)));
        hair_point[i] = hair_point_base[i];
    }
}

void Fur::update() {
    for (int i = 0; i < HAIR_NUM; ++i) {
        const Vector2 back_force = Vector2Scale(Vector2Subtract(hair_point_base[i], hair_point[i]), 3.0f);
        const Vector2 sum_force = Vector2Scale(Vector2Add(back_force, hair_force[i]), GetFrameTime());

        hair_point[i] = Vector2Add(hair_point[i], sum_force);
        hair_force[i] = Vector2Scale(hair_force[i], std::clamp(1.0f - 3*GetFrameTime(), 0.0f, 1.0f));
    }
}

void Fur::draw() const {
    for (int i = 0; i < HAIR_NUM; ++i) {
        DrawLineEx(hair_root[i], hair_point[i], 1, BLACK);
    }
}

void Fur::add_pull_force(const float force_pos_deg, const float force_range_deg, const Vector2 force) {

    const int mid_index = static_cast<int>(std::floorf(HAIR_NUM * force_pos_deg / 360.0f));
    const int index_range = static_cast<int>(std::floorf(HAIR_NUM * force_range_deg / 360.0f));

    for (int i= 0; i< index_range; ++i) {
        int index = mid_index + i;
        const Vector2 pull_force = Vector2Scale(force,  1 - static_cast<float>(i) / static_cast<float>(index_range));
        if (index >= HAIR_NUM) {index -= HAIR_NUM;}
        hair_force[index] = Vector2Add(hair_force[index], pull_force);
        if (i == 0) {continue;}
        index = mid_index - i;
        if (index < 0) {index += HAIR_NUM;}
        hair_force[index] = Vector2Add(hair_force[index], pull_force);
    }
}

void Fur::add_twist_force(const float pos_degree, const float end_degree, const float force, const bool is_clockwise) {
    const int start_index = static_cast<int>(std::floorf(HAIR_NUM * pos_degree / 360.0f));
    const int index_range = static_cast<int>(std::floorf(HAIR_NUM * end_degree / 360.0f));

    for (int i=0; i< index_range; ++i) {
        int index = is_clockwise ? start_index + i : start_index - i;
        if (index >= HAIR_NUM) {index -= HAIR_NUM;}
        if (index < 0) {index += HAIR_NUM;}
        const float scaled_force = force * ( 1 - static_cast<float>(i) / static_cast<float>(index_range));
        const float degree = static_cast<float>(index) * (360.0f / HAIR_NUM) * DEG2RAD;
        const Vector2 direction = Vector2Rotate({.x = std::cosf(degree), .y = std::sinf(degree)},
            is_clockwise ? PI/2.0f : -PI/2.0f);
        const Vector2 twist_force = Vector2Scale(direction, scaled_force);
        hair_force[index] = Vector2Add(hair_force[index], twist_force);
    }
}
