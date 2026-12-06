//
// Created by 吴 歆韵 on 2026/12/6.
//

#ifndef DESKTOP_PET_CXX_LIMB_HXX
#define DESKTOP_PET_CXX_LIMB_HXX

#include "raylib.h"

class Limb {
    const Vector2 anker_base;
    const Vector2 paw_base;

    Vector2 body_position{};
    Vector2 points[3]{};
    // Vector2 anker{};
    // Vector2 paw{};
    // Vector2 elbow{};

    void calculate_elbow();

public:
    Limb(Vector2, Vector2);
    ~Limb() = default;

    void update(Vector2);
    void draw() const;
};


#endif //DESKTOP_PET_CXX_LIMB_HXX
