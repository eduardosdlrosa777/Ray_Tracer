
#include <gtest/gtest.h>
#include "../src/SceneAndReedingJson/CameraConfig.hpp"
#include "../src/Vector_Rays/Vector.h"
#include <stdexcept>

/*
Archivo que se encarga de realizar las pruebas de cada método del
objeto CameraConfig
@autor Salvalovers
@since November 2026
*/


TEST(CameraConfigTest, ConstructorValoresValidos) {
    Vector posicion(0, 1, 3);
    Vector mira_a(0, 0, -3);

    scn::CameraConfig camara(posicion, mira_a, 60);

    EXPECT_DOUBLE_EQ(camara.getFov(), 60);

    EXPECT_EQ(camara.getPosicion().muestraX(), 0);
    EXPECT_EQ(camara.getPosicion().muestraY(), 1);
    EXPECT_EQ(camara.getPosicion().muestraZ(), 3);

    EXPECT_EQ(camara.getMira_a().muestraX(), 0);
    EXPECT_EQ(camara.getMira_a().muestraY(), 0);
    EXPECT_EQ(camara.getMira_a().muestraZ(), -3);
}

TEST(CameraConfigTest, ModificarFov) {
    Vector posicion(0, 1, 3);
    Vector mira_a(0, 0, -3);

    scn::CameraConfig camara(posicion, mira_a, 60);

    camara.setFov(90);

    EXPECT_DOUBLE_EQ(camara.getFov(), 90);
}

TEST(CameraConfigTest, ModificarPosicion) {
    Vector posicion(0, 1, 3);
    Vector mira_a(0, 0, -3);

    scn::CameraConfig camara(posicion, mira_a, 60);

    Vector nuevaPosicion(2, 3, 4);
    camara.setPosicion(nuevaPosicion);

    EXPECT_EQ(camara.getPosicion().muestraX(), 2);
    EXPECT_EQ(camara.getPosicion().muestraY(), 3);
    EXPECT_EQ(camara.getPosicion().muestraZ(), 4);
}

TEST(CameraConfigTest, ModificarMiraA) {
    Vector posicion(0, 1, 3);
    Vector mira_a(0, 0, -3);

    scn::CameraConfig camara(posicion, mira_a, 60);

    Vector nuevaMira(1, 2, -5);
    camara.setMira_a(nuevaMira);

    EXPECT_EQ(camara.getMira_a().muestraX(), 1);
    EXPECT_EQ(camara.getMira_a().muestraY(), 2);
    EXPECT_EQ(camara.getMira_a().muestraZ(), -5);
}

TEST(CameraConfigTest, FovInvalido) {
    Vector posicion(0, 1, 3);
    Vector mira_a(0, 0, -3);

    EXPECT_THROW(
        scn::CameraConfig(posicion, mira_a, 0),
        std::invalid_argument
    );
}
