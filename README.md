# ampli-pam8302a
cómo usar amplificador pam8302a con microcontroladores, repo no considera otros usos

## Como se organiza el repositorio 

## Hardware

### Que es el PAM8302A

Es un pequeño amplificador de audio que funciona como un megáfono para el microcontrolador, ya que estos pueden crear sonidos, pero su señal eléctrica es muy débil. Si se conecta un parlante directamente, apenas se escuchará y se podría dañar la placa. El PAM8302A toma esa señal débil y le da la fuerza necesaria para que un parlante pequeño suene fuerte y claro

<br>

### Antes de conectar

Cuando queremos crear sonido en un proyecto de electrónica, nos encontramos con que existen dos grandes grupos de microcontroladores: los que ya traen integrado un componente llamado DAC y los que no lo incluyen de fábrica

#### ¿Qué es un DAC?

Conversor Digital a Analógico, funciona como un traductor entre tu microcontrolador y el mundo del sonido. Porque estas máquinas entregan o no voltaje, es decir 0 y 1 o señales digitales. En cambio el sonido posee diferentes niveles y matices que se les llaman analógicas

El DAC toma los números que calcula el microcontrolador y los traduce en una onda de sonido real y fluida para que el amplificador pueda hacerla sonar fuerte y clara por el parlante.

#### Microcontroladores con DAC

- ESP32 (versión clásica)

- Arduino Uno R4 (Minima y WiFi)

- Placas de audio especializado (como Daisy o ciertos modelos de Teensy)

#### Microcontroladores sin DAC

- Arduino Uno (R3), Arduino Nano y Arduino Mega

- Raspberry Pi Pico y Pico 2

- ESP8266 (NodeMCU / Wemos D1)

<br>

### Conexiones

- `VIN` Corresponde a la conexión de alimentación, es decir, desde donde obtiene la energía. Funciona dentro del rango de 2.5V a 5.5V (La mayoría de microcontroladores pueden entregar 3.3V o 5V)

- `GND` Parte fundamental para cerrar el circuito, debe estar conectado al GND del proyecto o del microcotrolador 

- `A+` Recibe la señal de audio desde el microcontrolador

- `A-` Comunmente conectado a GND

- `+` Una de las señales que se conecta al parlante

- `-` La otra señal entregada por el parlante. Es **importante** no conectar a GND, ya que los amplificadores de clase D entregan señales balanceadas

<br>

## Software