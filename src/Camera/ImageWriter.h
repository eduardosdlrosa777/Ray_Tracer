#ifndef IMAGE_WRITER_H
#define IMAGE_WRITER_H

#include <string>
#include <vector>
#include "../lighting/Color.h"

/**
 * @brief Se encarga de exportar un framebuffer de colores
 * a un archivo de imagen en formato PPM (P3).
 */
class ImageWriter {
public:
    /**
     * @brief Guarda los pixeles en un archivo .ppm.
     *
     * @param rutaArchivo Ruta de salida (ej. "render.ppm").
     * @param pixeles Vector plano con los colores en orden fila por fila.
     * @param ancho Ancho de la imagen en pixeles.
     * @param alto Alto de la imagen en pixeles.
     * @throws std::invalid_argument si las dimensiones no coinciden con el vector.
     * @throws std::runtime_error si no se puede abrir o escribir el archivo.
     */
    static void guardarPPM(const std::string& rutaArchivo,
                           const std::vector<Color>& pixeles,
                           int ancho,
                           int alto);
};

#endif