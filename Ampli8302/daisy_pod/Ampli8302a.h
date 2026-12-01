// Ampli8302a: controla el pin SD del PAM8302A
// Version para Daisy Pod (libDaisy)
// Pines libres en la Pod: D7, D8, D9, D10, D11, D12, D16 y D22
#pragma once
#include "daisy_pod.h"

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
