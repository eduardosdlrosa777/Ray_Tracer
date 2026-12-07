#include "ImageWriter.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <stdexcept>

namespace {
    // Limita el componente de color al rango [0.0, 1.0] y lo escala a [0, 255]
    int convertirCanalRGB(double valor) {
        if (!std::isfinite(valor)) {
            return 0;
        }
        double acotado = std::clamp(valor, 0.0, 1.0);
        return static_cast<int>(std::round(acotado * 255.0));
    }
}

void ImageWriter::guardarPPM(const std::string& rutaArchivo,
                             const std::vector<Color>& pixeles,
                             int ancho,
                             int alto) {
    if (ancho <= 0 || alto <= 0) {
        throw std::invalid_argument("Las dimensiones de la imagen deben ser positivas.");
    }

    if (pixeles.size() != static_cast<size_t>(ancho) * static_cast<size_t>(alto)) {
        throw std::invalid_argument("El tamano del framebuffer no coincide con ancho * alto.");
    }

    std::ofstream archivo(rutaArchivo);
    if (!archivo.is_open()) {
        throw std::runtime_error("No se pudo crear el archivo de salida: " + rutaArchivo);
    }

    // Cabecera estándar PPM P3 (texto plano RGB 0-255)
    archivo << "P3\n" << ancho << " " << alto << "\n255\n";

    for (const auto& color : pixeles) {
        int r = convertirCanalRGB(color.muestraX());
        int g = convertirCanalRGB(color.muestraY());
        int b = convertirCanalRGB(color.muestraZ());

        archivo << r << " " << g << " " << b << "\n";
    }

    if (!archivo) {
        throw std::runtime_error("Ocurrio un error al escribir los datos en: " + rutaArchivo);
    }
}