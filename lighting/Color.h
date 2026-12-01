#pragma once

#include "Vector.h"

// Los componentes x, y, z del vector representan rojo, verde y azul.
using Color = Vector;

// Limita cada componente del color al intervalo [0, 1].
Color limitarColor(const Color &c);