#include "Ampli8302a.h"

using namespace daisy;

Ampli8302a::Ampli8302a(Pin nuevoPinSD)
{
    pinSD     = nuevoPinSD;
    encendido = false;
}

void Ampli8302a::iniciar()
{
    salidaSD.Init(pinSD, GPIO::Mode::OUTPUT);
    salidaSD.Write(false);

    // La hoja de datos sugiere esperar 10 ms antes de activar SD
    System::Delay(10);
    encender();
}

void Ampli8302a::encender()
{
    salidaSD.Write(true);
    encendido = true;
}

void Ampli8302a::silenciar()
{
    salidaSD.Write(false);
    encendido = false;
}

void Ampli8302a::alternar()
{
    if(encendido)
    {
        silenciar();
    }
    else
    {
        encender();
    }
}
