//
// Created by 吴 歆韵 on 2026/12/6.
//

#include "limb.hxx"
#include "raymath.h"

Limb::Limb(const Vector2 body, const Vector2 paw):
    anker_base(body), paw_base(paw)
{}

void Limb::update(const Vector2 bp) {
    body_position = bp;

    points[0] = Vector2Add(body_position, anker_base);
    points[2] = Vector2Add(body_position, paw_base);
    calculate_elbow();
}

void Limb::draw() const {
    DrawSplineBezierQuadratic(points, 3, 5.0f, BLACK);
}

void Limb::calculate_elbow() {
    const auto [x, y] = Vector2Subtract(points[0], points[2]);
    const Vector2 perpendicular = Vector2Normalize({.x = -y, .y = x});
    const Vector2 mid = Vector2Scale(Vector2Add(points[0], points[2]), 0.5f);
    const float distance = (points[2].x - points[0].x) * 2;

    points[1] = Vector2Add(mid, Vector2Scale(perpendicular, distance));
}
