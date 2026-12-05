#pragma once

#include "../Vector_Rays/Vector.h"

struct HitRecord {
    double t = 0.0;
    Vector punto;
    Vector normal;
    Vector color;
    bool frontal = false;
};