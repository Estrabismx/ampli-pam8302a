// Ampli8302a: controla el pin SD del PAM8302A
// Version para Daisy Seed (libDaisy)
#pragma once
#include "daisy_seed.h"

class Ampli8302a
{
  public:
    // Pin conectado a SD, por ejemplo daisy::seed::D7
    daisy::Pin pinSD;
    // true si el ampli esta encendido
    bool encendido;

    Ampli8302a(daisy::Pin nuevoPinSD);

    // Configura pinSD como salida y enciende el ampli.
    // Llamar despues de hw.Init()
    void iniciar();
    // SD en alto: el ampli suena
    void encender();
    // SD en bajo: el ampli queda en suspension
    void silenciar();
    // Cambia entre encendido y silenciado
    void alternar();

  private:
    daisy::GPIO salidaSD;
};
