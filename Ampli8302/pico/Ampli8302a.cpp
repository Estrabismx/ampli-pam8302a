#include "Ampli8302a.h"
#include "pico/stdlib.h"

Ampli8302a::Ampli8302a(int nuevoPinSD)
{
    pinSD     = nuevoPinSD;
    encendido = false;
}

void Ampli8302a::iniciar()
{
    gpio_init(pinSD);
    gpio_put(pinSD, false);
    gpio_set_dir(pinSD, GPIO_OUT);

    // La hoja de datos sugiere esperar 10 ms antes de activar SD
    sleep_ms(10);
    encender();
}

void Ampli8302a::encender()
{
    gpio_put(pinSD, true);
    encendido = true;
}

void Ampli8302a::silenciar()
{
    gpio_put(pinSD, false);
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
