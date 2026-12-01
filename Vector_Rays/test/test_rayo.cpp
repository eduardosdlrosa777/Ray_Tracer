#include <gtest/gtest.h>
#include "Vector.h"
#include <cmath>
#include "Rayo.h"

/*
Archivo que se encarga de realizar las pruebas de cada método del
objeto Rayo
@autor Salvalovers
@since November 2026
*/

//Constructores y getters

TEST(RayoTest, ConstructoresYGetters){
    Rayo rayoPorDefecto;
    Vector origen = rayoPorDefecto.muestraOrigen();
    EXPECT_DOUBLE_EQ(origen.muestraX(), 0.0);
    EXPECT_DOUBLE_EQ(origen.muestraY(), 0.0);
    EXPECT_DOUBLE_EQ(origen.muestraZ(), 0.0);
    Vector direccion = rayoPorDefecto.muestraDireccion();
    EXPECT_DOUBLE_EQ(direccion.muestraX(), 1.0);
    EXPECT_DOUBLE_EQ(direccion.muestraY(), 1.0);
    EXPECT_DOUBLE_EQ(direccion.muestraZ(), 1.0);

    Rayo r(Vector o1(1.2, 0.5, 3.4), Vector d1(3.4, 9.5, -0.3));
    Vector o = r.muestraOrigen();
    Vector d = r.muestraDireccion();
    EXPECT_DOUBLE_EQ(o.muestraX(), 1.2);
    EXPECT_DOUBLE_EQ(o.muestraY(), 0.5);
    EXPECT_DOUBLE_EQ(o.muestraZ(), 3.4);
    EXPECT_DOUBLE_EQ(d.muestraX(), 3.4);
    EXPECT_DOUBLE_EQ(d.muestraY(), 9.5);
    EXPECT_DOUBLE_EQ(d.muestraZ(), -0.3);
    
}

//Setters

TEST(RayoTest, Setters){
    Rayo r(Vector v1(1.2, -6.0, -3.2), Vector v2(-5.2, 0.0, 1.9));
    Vector o = r.muestraOrigen();
    EXPECT_DOUBLE_EQ(o.muestraX(), 1.2);
    EXPECT_DOUBLE_EQ(o.muestraY(), -6.0);
    EXPECT_DOUBLE_EQ(o.muestraZ(), -3.2);
    Vector d = r.muestraDireccion();
    EXPECT_DOUBLE_EQ(d.muestraX(), -5.2);
    EXPECT_DOUBLE_EQ(d.muestraY(), 0.0);
    EXPECT_DOUBLE_EQ(d.muestraZ(), 1.9);
    
    r.cambiaOrigen(Vector v3(3.8, -0.3, -0.2));
    Vector o2 = r.muestraOrigen();
    EXPECT_DOUBLE_EQ(o2.muestraX(), 3.8);
    EXPECT_DOUBLE_EQ(o2.muestraY(), -0.3);
    EXPECT_DOUBLE_EQ(o2.muestraZ(), -0.2);

    r.cambiaDireccion(Vector v);
    Vector d2 = r.muestraDireccion();
    EXPECT_DOUBLE_EQ(d2.muestraX(), 0.0);
    EXPECT_DOUBLE_EQ(d2.muestraY(), 0.0);
    EXPECT_DOUBLE_EQ(d2.muestraZ(), 0.0);
}

//Fórmula
TEST(RayoTest, Formula){
    Rayo r;
    Vector v = r.puntoEn(0.0);
    EXPECT_DOUBLE_EQ(v.muestraX(), 0.0);
    EXPECT_DOUBLE_EQ(v.muestraX(), 0.0);
    EXPECT_DOUBLE_EQ(v.muestraX(), 0.0);

    Rayo r2(Vector v(8.9, -0.1, -2.3), Vector v2(6.7, 1.9, -0.7));
    Vector v2 = r2.puntoEn(0.0);
    EXPECT_DOUBLE_EQ(v2.muestraX(), 8.9);
    EXPECT_DOUBLE_EQ(v2.muestraX(), -0.1);
    EXPECT_DOUBLE_EQ(v2.muestraX(), -2.3);
}

