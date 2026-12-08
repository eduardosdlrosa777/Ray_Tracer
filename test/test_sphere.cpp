
#include <gtest/gtest.h>
#include "Vector.h"
#include "Rayo.h"
#include "Sphere.h"
#include "HitRecord.h"
#include <cmath>
#include <stdexcept>

/*
Archivo que se encarga de realizar las pruebas del objeto Sphere
@autor Salvalovers
@since December 2026
*/

// Constructor y validación del radio
TEST(SphereTest, Constructor) {

    Vector centro(0.0, 0.0, 0.0);
    Color color(1.0, 0.0, 0.0);

    EXPECT_NO_THROW(Sphere esfera(centro, 2.0, color));

    EXPECT_THROW(Sphere esfera(centro, 0.0, color),
                 std::invalid_argument);

    EXPECT_THROW(Sphere esfera(centro, -2.0, color),
                 std::invalid_argument);
}

// Intersección frontal
TEST(SphereTest, HitFrontal) {

    Vector centro(0.0, 0.0, 0.0);
    Color color(1.0, 0.0, 0.0);

    Sphere esfera(centro, 1.0, color);

    Rayo rayo(Vector(0.0, 0.0, -3.0),
              Vector(0.0, 0.0, 1.0));

    HitRecord rec;

    EXPECT_TRUE(esfera.hit(rayo, 0.001, 100.0, rec));

    EXPECT_NEAR(rec.t, 2.0, 1e-9);

    EXPECT_NEAR(rec.punto.muestraX(), 0.0, 1e-9);
    EXPECT_NEAR(rec.punto.muestraY(), 0.0, 1e-9);
    EXPECT_NEAR(rec.punto.muestraZ(), -1.0, 1e-9);

    EXPECT_TRUE(rec.frontal);

    EXPECT_NEAR(rec.normal.muestraX(), 0.0, 1e-9);
    EXPECT_NEAR(rec.normal.muestraY(), 0.0, 1e-9);
    EXPECT_NEAR(rec.normal.muestraZ(), -1.0, 1e-9);
}

// Intersección desde el interior
TEST(SphereTest, HitPosterior) {

    Vector centro(0.0, 0.0, 0.0);
    Color color(1.0, 0.0, 0.0);

    Sphere esfera(centro, 1.0, color);

    Rayo rayo(Vector(0.0, 0.0, 0.0),
              Vector(0.0, 0.0, 1.0));

    HitRecord rec;

    EXPECT_TRUE(esfera.hit(rayo, 0.001, 100.0, rec));

    EXPECT_NEAR(rec.t, 1.0, 1e-9);

    EXPECT_FALSE(rec.frontal);

    EXPECT_NEAR(rec.normal.muestraX(), 0.0, 1e-9);
    EXPECT_NEAR(rec.normal.muestraY(), 0.0, 1e-9);
    EXPECT_NEAR(rec.normal.muestraZ(), -1.0, 1e-9);
}
