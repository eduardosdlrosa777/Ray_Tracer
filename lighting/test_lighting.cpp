#include <gtest/gtest.h>
#include <cmath>
#include <memory>
#include <vector>

#include "Color.h"
#include "Lighting.h"
#include "Luz.h"
#include "Plane.h"
#include "Rayo.h"
#include "Shadow.h"
#include "Sphere.h"
#include "scene.hpp"

/*
Archivo que se encarga de realizar las pruebas del módulo de
iluminación y sombras
*/

// Escena base: luz ambiental 0.1, una luz encima de la esfera,
// una esfera roja en (0, 0, -3) y un plano en y = -1
static scn::Scene escenaBase(double intensidad)
{
    scn::Scene escena(scn::ImageConfig(400, 225),
                      scn::CameraConfig(Vector(0, 1, 3), Vector(0, 0, -3), 60),
                      Vector(0.6, 0.8, 1.0), 0.1);
    escena.agregarLuz(Luz{Vector(0, 5, -3), intensidad});
    escena.agregarFigura(std::make_unique<Sphere>(Vector(0, 0, -3), 1.0, Vector(0.9, 0.3, 0.2)));
    escena.agregarFigura(std::make_unique<Plane>(Vector(0, -1, 0), Vector(0, 1, 0), Vector(0.8, 0.8, 0.8)));
    return escena;
}

// Construye un HitRecord a mano
static HitRecord impacto(const Vector &punto, const Vector &normal, const Color &color)
{
    HitRecord rec;
    rec.punto = punto;
    rec.normal = normal;
    rec.color = color;
    return rec;
}

static void esperaColor(const Color &c, double r, double g, double b)
{
    EXPECT_NEAR(c.muestraX(), r, 1e-9);
    EXPECT_NEAR(c.muestraY(), g, 1e-9);
    EXPECT_NEAR(c.muestraZ(), b, 1e-9);
}

// limitarColor
TEST(ColorTest, LimitarDentroDelRango)
{
    esperaColor(limitarColor(Color(0.2, 0.5, 0.9)), 0.2, 0.5, 0.9);
}

TEST(ColorTest, LimitarFueraDelRango)
{
    esperaColor(limitarColor(Color(1.7, -0.3, 1.0)), 1.0, 0.0, 1.0);
}

// shadow
TEST(ShadowTest, CaminoLibre)
{
    std::vector<std::unique_ptr<Hittable>> objetos;
    objetos.push_back(std::make_unique<Sphere>(Vector(5, 0, 0), 1.0, Color(1, 1, 1)));

    Rayo haciaLuz(Vector(0, 0, 0), Vector(0, 1, 0));
    EXPECT_FALSE(shadow(haciaLuz, 10.0, objetos));
}

TEST(ShadowTest, ObjetoEntreElPuntoYLaLuz)
{
    std::vector<std::unique_ptr<Hittable>> objetos;
    objetos.push_back(std::make_unique<Sphere>(Vector(0, 3, 0), 1.0, Color(1, 1, 1)));

    Rayo haciaLuz(Vector(0, 0, 0), Vector(0, 1, 0));
    EXPECT_TRUE(shadow(haciaLuz, 10.0, objetos));
}

TEST(ShadowTest, ObjetoDetrasDeLaLuz)
{
    // La esfera está en y = 8, pero la luz está en y = 5
    std::vector<std::unique_ptr<Hittable>> objetos;
    objetos.push_back(std::make_unique<Sphere>(Vector(0, 8, 0), 1.0, Color(1, 1, 1)));

    Rayo haciaLuz(Vector(0, 0, 0), Vector(0, 1, 0));
    EXPECT_FALSE(shadow(haciaLuz, 5.0, objetos));
}

// ComputeLighting
TEST(LightingTest, LuzDeFrente)
{
    // Punto más alto de la esfera con la luz justo encima: c * (0.1 + 1)
    scn::Scene escena = escenaBase(1.0);
    HitRecord rec = impacto(Vector(0, 1, -3), Vector(0, 1, 0), Color(0.9, 0.3, 0.2));
    esperaColor(ComputeLighting(rec, escena), 0.99, 0.33, 0.22);
}

TEST(LightingTest, PuntoEnSombra)
{
    // Una esfera tapa la luz, solo queda la ambiental: c * 0.1
    scn::Scene escena = escenaBase(1.0);
    escena.agregarFigura(std::make_unique<Sphere>(Vector(0, 3.5, -3), 0.5, Color(1, 1, 1)));
    HitRecord rec = impacto(Vector(0, 1, -3), Vector(0, 1, 0), Color(0.9, 0.3, 0.2));
    esperaColor(ComputeLighting(rec, escena), 0.09, 0.03, 0.02);
}

TEST(LightingTest, PlanoBajoLaEsfera)
{
    // La esfera le hace sombra al plano
    scn::Scene escena = escenaBase(1.0);
    HitRecord rec = impacto(Vector(0, -1, -3), Vector(0, 1, 0), Color(0.8, 0.8, 0.8));
    esperaColor(ComputeLighting(rec, escena), 0.08, 0.08, 0.08);
}

TEST(LightingTest, PlanoIluminadoSinAutoSombra)
{
    // Usamos el hit real del plano para comprobar que no se tapa a sí mismo
    scn::Scene escena = escenaBase(1.0);
    HitRecord rec;
    Rayo rayo(Vector(4, 1, -3), Vector(0, -1, 0));
    ASSERT_TRUE(escena.getFiguras()[1]->hit(rayo, 1e-6, 100.0, rec));

    double coseno = 6.0 / std::sqrt(16.0 + 36.0);
    double esperado = 0.8 * (0.1 + coseno);
    esperaColor(ComputeLighting(rec, escena), esperado, esperado, esperado);
}

TEST(LightingTest, LuzPorDetras)
{
    // La normal apunta hacia abajo y la luz está arriba: solo ambiental
    scn::Scene escena = escenaBase(1.0);
    HitRecord rec = impacto(Vector(0, -1, -3), Vector(0, -1, 0), Color(0.9, 0.3, 0.2));
    esperaColor(ComputeLighting(rec, escena), 0.09, 0.03, 0.02);
}

TEST(LightingTest, ResultadoLimitado)
{
    // Con intensidad 2 el rojo pasaría de 1, se limita
    scn::Scene escena = escenaBase(2.0);
    HitRecord rec = impacto(Vector(0, 1, -3), Vector(0, 1, 0), Color(0.9, 0.3, 0.2));
    esperaColor(ComputeLighting(rec, escena), 1.0, 0.63, 0.42);
}

TEST(LightingTest, SinLuces)
{
    // Sin luces solo queda la ambiental
    scn::Scene escena(scn::ImageConfig(400, 225),
                      scn::CameraConfig(Vector(0, 1, 3), Vector(0, 0, -3), 60),
                      Vector(0.6, 0.8, 1.0), 0.1);
    HitRecord rec = impacto(Vector(0, 1, -3), Vector(0, 1, 0), Color(0.9, 0.3, 0.2));
    esperaColor(ComputeLighting(rec, escena), 0.09, 0.03, 0.02);
}