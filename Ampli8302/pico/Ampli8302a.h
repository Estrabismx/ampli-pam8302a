// Ampli8302a: controla el pin SD del PAM8302A
// Version para Raspberry Pi Pico (Pico SDK)
#pragma once

class Ampli8302a
{
  public:
    // GPIO conectado a SD
    int pinSD;
    // true si el ampli esta encendido
    bool encendido;

    Ampli8302a(int nuevoPinSD);

    // Configura pinSD como salida y enciende el ampli
    void iniciar();
    // SD en alto: el ampli suena
    void encender();
    // SD en bajo: el ampli queda en suspension
    void silenciar();
    // Cambia entre encendido y silenciado
    void alternar();
};
