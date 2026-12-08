#include <gtest/gtest.h>
#include "../src/SceneAndReedingJson/SceneLoader.hpp"
#include "../src/SceneAndReedingJson/Scene.hpp"
#include <iostream>
#include <string>
#include <stdexcept>


TEST(SceneLoaderTest,CreacionDeEscena) {
    scn::SceneLoader loader;

     EXPECT_NO_THROW({
    scn::Scene escena = loader.cargarEscena(std::string("json/escena.json"));
     });
}
TEST(SceneLoaderTest, VerificarDatosCargados) {
    scn::SceneLoader loader;

    scn::Scene escena = loader.cargarEscena("json/escena.json");
    EXPECT_EQ(escena.getImagen().getAncho(), 800);
    EXPECT_EQ(escena.getImagen().getAlto(), 450);
}
TEST(SceneLoaderTest, ArchivoInexistente) {
    scn::SceneLoader loader;

    EXPECT_THROW(
        loader.cargarEscena("json/no_existe.json"),
        std::exception
    );
}
TEST(SceneLoaderTest, JSONInvalido) {
    scn::SceneLoader loader;

    EXPECT_THROW(
        loader.cargarEscena("json/escena_invalida.json"),
        std::exception
    );
}
