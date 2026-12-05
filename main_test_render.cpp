#include <iostream>
#include <fstream>
#include <vector>
#include <memory>
#include <limits>
#include <algorithm>

#include "Vector_Rays/Vector.h"
#include "Vector_Rays/Rayo.h"
#include "lighting/Color.h"
#include "geometry/Hittable.h"
#include "geometry/Sphere.h"
#include "geometry/Plane.h"

Color calcularColorRayo(const Rayo& r, const std::vector<std::unique_ptr<Hittable>>& escena) {
    HitRecord rec_cercano;
    bool impacto = false;
    double mas_cercano = std::numeric_limits<double>::infinity();

    for (const auto& objeto : escena) {
        HitRecord rec_temp;
        if (objeto->hit(r, 1e-4, mas_cercano, rec_temp)) {
            impacto = true;
            mas_cercano = rec_temp.t;
            rec_cercano = rec_temp;
        }
    }

    if (impacto) {
        // Sombreado direccional simple simulando una luz desde arriba-derecha (1, 1, 1)
        Vector dir_luz = Vector(1.0, 1.0, 1.0).normalizacion();
        double intensidad = std::max(0.15, rec_cercano.normal.productoPunto(dir_luz)); // 0.15 luz ambiental
        return limitarColor(rec_cercano.color.multEscalar(intensidad));
    }

    // Degradado de cielo si el rayo no golpea nada
    double t = 0.5 * (r.muestraDireccion().muestraY() + 1.0);
    Color blanco(1.0, 1.0, 1.0);
    Color azul_cielo(0.5, 0.7, 1.0);
    return blanco.multEscalar(1.0 - t).sumaVectores(azul_cielo.multEscalar(t));
}

int main() {
    // 1. Resolución de imagen (16:9)
    const int ancho = 800;
    const int alto = 450;

    // 2. Cámara fija básica en el origen mirando hacia -Z
    double alto_viewport = 2.0;
    double ancho_viewport = alto_viewport * (static_cast<double>(ancho) / alto);
    double distancia_focal = 1.0;

    Vector origen(0.0, 0.5, 0.0);
    Vector horizontal(ancho_viewport, 0.0, 0.0);
    Vector vertical(0.0, alto_viewport, 0.0);
    Vector esquina_inf_izq = origen
        .restaVectores(horizontal.multEscalar(0.5))
        .restaVectores(vertical.multEscalar(0.5))
        .restaVectores(Vector(0.0, 0.0, distancia_focal));

    // 3. Escena de prueba: 2 esferas y 1 plano (piso)
    std::vector<std::unique_ptr<Hittable>> escena;
    escena.push_back(std::make_unique<Sphere>(Vector(0.0, 0.5, -2.5), 0.5, Color(0.9, 0.2, 0.2)));   // Esfera roja
    escena.push_back(std::make_unique<Sphere>(Vector(1.1, 0.4, -2.2), 0.4, Color(0.2, 0.4, 0.9)));   // Esfera azul
    escena.push_back(std::make_unique<Plane>(Vector(0.0, 0.0, 0.0), Vector(0.0, 1.0, 0.0), Color(0.4, 0.8, 0.4))); // Piso verde

    // 4. Generar archivo PPM
    std::ofstream archivo("prueba_geometria.ppm");
    archivo << "P3\n" << ancho << " " << alto << "\n255\n";

    for (int j = alto - 1; j >= 0; --j) {
        for (int i = 0; i < ancho; ++i) {
            double u = static_cast<double>(i) / (ancho - 1);
            double v = static_cast<double>(j) / (alto - 1);

            Vector destino = esquina_inf_izq
                .sumaVectores(horizontal.multEscalar(u))
                .sumaVectores(vertical.multEscalar(v));
            Rayo r(origen, destino.restaVectores(origen));

            Color col = calcularColorRayo(r, escena);

            int ir = static_cast<int>(255.999 * col.muestraX());
            int ig = static_cast<int>(255.999 * col.muestraY());
            int ib = static_cast<int>(255.999 * col.muestraZ());

            archivo << ir << " " << ig << " " << ib << "\n";
        }
    }

    archivo.close();
    std::cout << "Imagen generada con exito: prueba_geometria.ppm\n";
    return 0;
}