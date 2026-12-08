#include <gtest/gtest.h>
#include "../src/SceneAndReedingJson/ImageConfig.hpp"
#include <stdexcept>

/*
Archivo que se encarga de realizar las pruebas de cada método del
objeto ImageConfig
@autor Salvalovers
@since November 2026
*/


TEST(ImageConfigTest, ConstructorValoresValidos) {
    scn::ImageConfig imagen(400, 225);

    EXPECT_EQ(imagen.getAncho(), 400);
    EXPECT_EQ(imagen.getAlto(), 225);
}

TEST(ImageConfigTest, ModificarDimensiones) {
    scn::ImageConfig imagen(400, 225);

    imagen.setAncho(800);
    imagen.setAlto(600);

    EXPECT_EQ(imagen.getAncho(), 800);
    EXPECT_EQ(imagen.getAlto(), 600);
}

TEST(ImageConfigTest, ConstructorAnchoInvalido) {
    EXPECT_THROW(
        scn::ImageConfig(-10, 225),
        std::invalid_argument
    );
}

TEST(ImageConfigTest, ConstructorAltoInvalido) {
    EXPECT_THROW(
        scn::ImageConfig(400, 0),
        std::invalid_argument
    );
}

TEST(ImageConfigTest, SetterAnchoInvalido) {
    scn::ImageConfig imagen(400, 225);

    EXPECT_THROW(
        imagen.setAncho(-10),
        std::invalid_argument
    );
}

TEST(ImageConfigTest, SetterAltoInvalido) {
    scn::ImageConfig imagen(400, 225);

    EXPECT_THROW(
        imagen.setAlto(0),
        std::invalid_argument
    );
}

