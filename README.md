# ampli-pam8302a
cómo usar amplificador pam8302a con microcontroladores, repo no considera otros usos

## Como se organiza el repositorio 

## Hardware

### Que es el PAM8302A

Es un pequeño amplificador de audio que funciona como un megáfono para el microcontrolador, ya que estos pueden crear sonidos, pero su señal eléctrica es muy débil. Si se conecta un parlante directamente, apenas se escuchará y se podría dañar la placa. El PAM8302A toma esa señal débil y le da la fuerza necesaria para que un parlante pequeño suene fuerte y claro

<br>

![pam8302a](./imagenes/pam8302a.jpg)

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

#### Opciones DAC

| Opción | Nombre | Tipo / Conexión | Ideal para | Placas recomendadas | ¿Necesita PAM8302A? | Dónde comprar (Chile e internacional) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| Opción 1 | **PCM5102A** | DAC de audio (I2S) | Música, voces y sonido limpio (trae salida de 3.5 mm). | ESP32, Raspberry Pi Pico / Pico 2 | Sí | **Chile:** [Pinout.cl](https://pinout.cl/producto/modulo-dac-de-audio-i2s-pcm5102a-con-salida-de-35-mm), [Mercado Libre](https://www.mercadolibre.cl/modulo-dac-estereo-i2s-audio-digital-pcm5102a-gk91/up/MLCU5086211436) <br> **Internacional:** AliExpress, Amazon |
| Opción 2 | **UDA1334A** | DAC de audio (I2S) | Música y voces claras; fácil de usar con voltajes de 3.3 V a 5 V. | ESP32, Raspberry Pi Pico, placas con I2S | Sí | **Chile:** [Afel.cl](https://afel.cl/products/modulo-conversor-analogo-digital-de-audio-dac-1334-uda1334a) <br> **Internacional:** [Adafruit](https://www.adafruit.com/product/3678), AliExpress |
| Opción 3 | **MCP4725** | DAC básico de 12 bits (I2C) | Tonos simples, ondas básicas o voltajes analógicos usando solo 2 cables (`SDA` y `SCL`). | Arduino Uno (R3), Nano, Mega, ESP8266 | Sí | **Chile:** [MechatronicStore](https://www.mechatronicstore.cl/modulo-dac-mcp4725-i2c-12-bits/), [MCI Electronics](https://mcielectronics.cl/shop/product/conversor-dac-12bit-i2c-sparkfun-29942/), [Paris.cl](https://www.paris.cl/modulo-dac-mcp4725-de-12-bits-i2c-MK6IJMA0BC.html) <br> **Internacional:** AliExpress, Adafruit |
| Opción 4 | **MAX98357A** | Todo en uno: DAC + Amplificador mono (I2S) | Simplificar conexiones al máximo; recibe audio digital y mueve el parlante directo. | ESP32, Raspberry Pi Pico / Pico 2 | No (lo reemplaza) | **Chile:** [Neltume Robotics](https://neltumerobotics.cl/productos/amplificador-i2s-max98357a), [Paris.cl](https://www.paris.cl/modulo-amplificador-audio-i2s-max98357-3w-arduino-MKY3CAYI2I.html), [Lider.cl](https://www.lider.cl/ip/f/amplificador-de-audio-nulllab-max98357a-i2s-y-altavoz-de-3-w/00071684272772) <br> **Internacional:** AliExpress, ElectroPeak |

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