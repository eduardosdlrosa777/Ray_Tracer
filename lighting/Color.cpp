#include "Color.h"

#include <algorithm>

Color limitarColor(const Color &c)
{
    // std::clamp(v, min, max) devuelve v si está en [min, max];
    // si no, devuelve el extremo más cercano.
    return Color(
        std::clamp(c.mostrarEjeX(), 0.0, 1.0),
        std::clamp(c.mostrarEjeY(), 0.0, 1.0),
        std::clamp(c.mostrarEjeZ(), 0.0, 1.0));
}