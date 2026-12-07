#include "Renderer.h"
#include "../geometry/HitRecord.h"
#include "../geometry/Hittable.h"
#include "../lighting/Lighting.h"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <thread>

Renderer::Renderer(const scn::Scene& escena)
    : escena(escena),
      camara(escena.getCamara(), escena.getImagen()) {}

Color Renderer::calcularColor(const Rayo& rayo) const {
    HitRecord impactoMasCercano;
    bool huboImpacto = false;
    double distanciaMasCercana = std::numeric_limits<double>::infinity();

    constexpr double tMin = 1e-4;

    for (const auto& figura : escena.getFiguras()) {
        HitRecord impactoTemporal;
        if (figura->hit(rayo, tMin, distanciaMasCercana, impactoTemporal)) {
            huboImpacto = true;
            distanciaMasCercana = impactoTemporal.t;
            impactoMasCercano = impactoTemporal;
        }
    }

    if (huboImpacto) {
        return ComputeLighting(impactoMasCercano, escena);
    }

    return escena.getFondo();
}

std::vector<Color> Renderer::renderizar(int numTrabajadores) const {
    const int ancho = escena.getImagen().getAncho();
    const int alto  = escena.getImagen().getAlto();

    std::vector<Color> framebuffer(static_cast<size_t>(ancho) * alto);

    unsigned int hilosAUsar = 1;
    if (numTrabajadores > 0) {
        hilosAUsar = static_cast<unsigned int>(numTrabajadores);
    } else {
        unsigned int hw = std::thread::hardware_concurrency();
        hilosAUsar = (hw > 0) ? hw : 1;
    }

    // No tiene sentido crear más hilos que filas en la imagen
    hilosAUsar = std::min(hilosAUsar, static_cast<unsigned int>(alto));

    auto renderizarRangoFilas = [&](int filaInicio, int filaFin) {
        for (int y = filaInicio; y < filaFin; ++y) {
            double v = (static_cast<double>(y) + 0.5) / static_cast<double>(alto);

            for (int x = 0; x < ancho; ++x) {
                double u = (static_cast<double>(x) + 0.5) / static_cast<double>(ancho);

                Rayo rayo = camara.generarRayo(u, v);
                framebuffer[static_cast<size_t>(y) * ancho + x] = calcularColor(rayo);
            }
        }
    };

    // Ejecución estrictamente secuencial cuando --trabajadores 1
    if (hilosAUsar == 1) {
        renderizarRangoFilas(0, alto);
        return framebuffer;
    }

    std::vector<std::thread> hilos;
    hilos.reserve(hilosAUsar);

    int filasPorHilo = alto / static_cast<int>(hilosAUsar);
    int filaActual = 0;

    for (unsigned int i = 0; i < hilosAUsar; ++i) {
        int filaFin = (i == hilosAUsar - 1) ? alto : (filaActual + filasPorHilo);
        hilos.emplace_back(renderizarRangoFilas, filaActual, filaFin);
        filaActual = filaFin;
    }

    for (auto& hilo : hilos) {
        hilo.join();
    }

    return framebuffer;
}