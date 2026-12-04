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

    Vector direccion = rayoPorDefecto.muestraDireccion(); //Ya está normalizado
    double norm = 1.0 / std::sqrt(3.0);
    EXPECT_NEAR(direccion.muestraX(), norm, 1e-9);
    EXPECT_NEAR(direccion.muestraY(), norm, 1e-9);
    EXPECT_NEAR(direccion.muestraZ(), norm, 1e-9);
    EXPECT_NEAR(direccion.norma(), 1.0, 1e-9);

    Vector entrada(3.4, 9.5, -0.3);
    Vector esperado = entrada.normalizacion();

    Rayo r(Vector(1.2, 0.5, 3.4), entrada);
    Vector o = r.muestraOrigen();
    Vector d = r.muestraDireccion();
    EXPECT_DOUBLE_EQ(o.muestraX(), 1.2);
    EXPECT_DOUBLE_EQ(o.muestraY(), 0.5);
    EXPECT_DOUBLE_EQ(o.muestraZ(), 3.4);

    EXPECT_NEAR(d.muestraX(), esperado.muestraX(), 1e-9);
    EXPECT_NEAR(d.muestraY(), esperado.muestraY(), 1e-9);
    EXPECT_NEAR(d.muestraZ(), esperado.muestraZ(), 1e-9);
    
}

//Setters

TEST(RayoTest, Setters){
    Vector inicial(-5.2, 0.0, 1.9);
    Vector inicialNorm = inicial.normalizacion();

    Rayo r(Vector(1.2, -6.0, -3.2), inicial);
    Vector o = r.muestraOrigen();
    EXPECT_DOUBLE_EQ(o.muestraX(), 1.2);
    EXPECT_DOUBLE_EQ(o.muestraY(), -6.0);
    EXPECT_DOUBLE_EQ(o.muestraZ(), -3.2);
    Vector d = r.muestraDireccion();
    EXPECT_NEAR(d.muestraX(), inicialNorm.muestraX(), 1e-9);
    EXPECT_NEAR(d.muestraY(), inicialNorm.muestraY(), 1e-9);
    EXPECT_NEAR(d.muestraZ(), inicialNorm.muestraZ(), 1e-9);
    
    r.cambiaOrigen(Vector(3.8, -0.3, -0.2));
    Vector o2 = r.muestraOrigen();
    EXPECT_DOUBLE_EQ(o2.muestraX(), 3.8);
    EXPECT_DOUBLE_EQ(o2.muestraY(), -0.3);
    EXPECT_DOUBLE_EQ(o2.muestraZ(), -0.2);

    //Con vector no nulo
    Vector nuevaDir(0.0, 3.0, 4.0);
    r.cambiaDireccion(nuevaDir);
    Vector d2 = r.muestraDireccion();
    EXPECT_NEAR(d2.muestraX(), 0.0, 1e-9);
    EXPECT_NEAR(d2.muestraY(), 0.6, 1e-9);
    EXPECT_NEAR(d2.muestraZ(), 0.8, 1e-9);

    //Con el nulo
    r.cambiaDireccion(Vector());
    Vector d0 = r.muestraDireccion();
    EXPECT_DOUBLE_EQ(d0.muestraX(), 0.0);
    EXPECT_DOUBLE_EQ(d0.muestraY(), 0.0);
    EXPECT_DOUBLE_EQ(d0.muestraZ(), 0.0);
}

//Fórmula P(t) = Origen + t*DirecciónNormalizada
TEST(RayoTest, Formula){
    Rayo r;
    Vector v = r.puntoEn(0.0);
    EXPECT_DOUBLE_EQ(v.muestraX(), 0.0);
    EXPECT_DOUBLE_EQ(v.muestraY(), 0.0);
    EXPECT_DOUBLE_EQ(v.muestraZ(), 0.0);

    //Con t = 2.5, (0,0,0) + 2.5*(1,1,1) = (2.5, 2.5, 2.5)

    Vector p1 = r.puntoEn(2.5);
    double esperadoP1 = 2.5 / std::sqrt(3.0);
    EXPECT_NEAR(p1.muestraX(), esperadoP1, 1e-9);
    EXPECT_NEAR(p1.muestraY(), esperadoP1, 1e-9);
    EXPECT_NEAR(p1.muestraZ(), esperadoP1, 1e-9);


    Rayo r2(Vector(8.9, -0.1, -2.3), Vector(3.0, 4.0, 0.0));
    //Con t = 0.0, debe devolver exactamente el origen
    Vector v2 = r2.puntoEn(0.0);
    EXPECT_NEAR(v2.muestraX(), 8.9, 1e-9);
    EXPECT_NEAR(v2.muestraY(), -0.1, 1e-9);
    EXPECT_NEAR(v2.muestraZ(), -2.3, 1e-9);

    //Con t=1.0, (8.9 + 0.6, -0.1 + 0.8, -2.3 - 0.0) = (9.5, 0.7, -2.3)
    Vector v3 = r2.puntoEn(1.0);
    EXPECT_NEAR(v3.muestraX(), 9.5, 1e-9);
    EXPECT_NEAR(v3.muestraY(), 0.7, 1e-9);
    EXPECT_NEAR(v3.muestraZ(), -2.3, 1e-9);

    //Con t = -2.0, (8.9 - 1.2, -0.1 - 1.6, -2.3 + 0.0) = (7.7, -1.7, -2.3)
    Vector v4 = r2.puntoEn(-2.0);
    EXPECT_NEAR(v4.muestraX(), 7.7, 1e-9);
    EXPECT_NEAR(v4.muestraY(), -1.7, 1e-9);
    EXPECT_NEAR(v4.muestraZ(), -2.3, 1e-9);
}

