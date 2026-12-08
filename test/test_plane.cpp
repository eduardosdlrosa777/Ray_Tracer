
#include <gtest/gtest.h>
#include "Vector.h"
#include "Rayo.h"
#include "Plane.h"
#include "HitRecord.h"
#include <cmath>

/*
Archivo que se encarga de realizar las pruebas del objeto Plane
@autor Salvalovers
@since December 2026
*/

// Constructor e intersección
TEST(PlaneTest, ConstructorYHit) {

    Vector punto(0.0, 0.0, 0.0);
    Vector normal(0.0, 1.0, 0.0);
    Color color(1.0, 0.0, 0.0);

    Plane plano(punto, normal, color);

    Rayo rayo(Vector(0.0, 2.0, 0.0),
              Vector(0.0, -1.0, 0.0));

    HitRecord rec;

    EXPECT_TRUE(plano.hit(rayo, 0.001, 100.0, rec));

    EXPECT_NEAR(rec.t, 2.0, 1e-9);

    EXPECT_NEAR(rec.punto.muestraX(), 0.0, 1e-9);
    EXPECT_NEAR(rec.punto.muestraY(), 0.0, 1e-9);
    EXPECT_NEAR(rec.punto.muestraZ(), 0.0, 1e-9);

    EXPECT_TRUE(rec.frontal);

    EXPECT_NEAR(rec.normal.muestraX(), 0.0, 1e-9);
    EXPECT_NEAR(rec.normal.muestraY(), 1.0, 1e-9);
    EXPECT_NEAR(rec.normal.muestraZ(), 0.0, 1e-9);
}

// Intersección por la parte posterior
TEST(PlaneTest, HitPosterior) {

    Vector punto(0.0, 0.0, 0.0);
    Vector normal(0.0, 1.0, 0.0);
    Color color(1.0, 0.0, 0.0);

    Plane plano(punto, normal, color);

    Rayo rayo(Vector(0.0, -2.0, 0.0),
              Vector(0.0, 1.0, 0.0));

    HitRecord rec;

    EXPECT_TRUE(plano.hit(rayo, 0.001, 100.0, rec));

    EXPECT_NEAR(rec.t, 2.0, 1e-9);

    EXPECT_FALSE(rec.frontal);

    EXPECT_NEAR(rec.normal.muestraX(), 0.0, 1e-9);
    EXPECT_NEAR(rec.normal.muestraY(), -1.0, 1e-9);
    EXPECT_NEAR(rec.normal.muestraZ(), 0.0, 1e-9);
}

// Rayo paralelo al plano
TEST(PlaneTest, HitParalelo) {

    Vector punto(0.0, 0.0, 0.0);
    Vector normal(0.0, 1.0, 0.0);
    Color color(1.0, 0.0, 0.0);

    Plane plano(punto, normal, color);

    Rayo rayo(Vector(0.0, 2.0, 0.0),
              Vector(1.0, 0.0, 0.0));

    HitRecord rec;

    EXPECT_FALSE(plano.hit(rayo, 0.001, 100.0, rec));
}
