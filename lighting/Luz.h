#pragma once

#include "Vector.h"

// Luz puntual: emite desde una posición con una intensidad dada.
// Corresponde a cada elemento de "luces" en el archivo de escena.
struct Luz
{
    Vector posicion;
    double intensidad = 1.0;
};