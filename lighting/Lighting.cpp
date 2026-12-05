#include "Lighting.h"

#include "Lighting.h"
#include "Luz.h"
#include "Shadow.h"
#include "../geometry/HitRecord.h"
#include "../geometry/Hittable.h"
#include "../Vector_Rays/Rayo.h"
#include "../SceneAndReedingJson/Scene.hpp"

Color ComputeLighting(const HitRecord &impacto, const scn::Scene &escena)
{
    // Iniciamos con la luz ambiental de la escena
    double luzTotal = escena.getLightAmb();

    // Obtenemos la normal del punto de impacto
    const Vector &normal = impacto.normal;

    // Recorremos todas las luces de la escena
    for (const Luz &luz : escena.getLuces())
    {
        // Calculamos el vector y la distancia del punto hacia la luz
        Vector haciaLuz = luz.posicion.restaVectores(impacto.punto);
        double distanciaLuz = haciaLuz.norma();

        // Si la luz está en el mismo punto, no aporta
        if (distanciaLuz == 0.0)
        {
            continue;
        }

        // Obtenemos la dirección unitaria hacia la luz
        Vector direccionLuz = haciaLuz.multEscalar(1.0 / distanciaLuz);

        // Verificamos que la luz llegue por el lado de la superficie
        double cosAngulo = normal.productoPunto(direccionLuz);
        if (cosAngulo <= 0.0)
        {
            continue;
        }

        // Verificamos si algún objeto tapa la luz
        Rayo rayoHaciaLuz(impacto.punto, direccionLuz);
        if (shadow(rayoHaciaLuz, distanciaLuz, escena.getFiguras()))
        {
            continue;
        }

        // Sumamos el aporte difuso de esta luz
        luzTotal += luz.intensidad * cosAngulo;
    }

    // Aplicamos la luz al color del objeto y lo limitamos a [0, 1]
    return limitarColor(impacto.color.multEscalar(luzTotal));
}