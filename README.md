# ampli-pam8302a
cómo usar amplificador pam8302a con microcontroladores, repo no considera otros usos

## Como se organiza el repositorio

```text
ampli-pam8302a/
├── Ampli8302/
│   ├── daisy_pod/
│   │   ├── Ampli8302a.cpp
│   │   └── Ampli8302a.h
│   ├── daisy_seed/
│   │   ├── Ampli8302a.cpp
│   │   └── Ampli8302a.h
│   └── pico/
│       ├── Ampli8302a.cpp
│       └── Ampli8302a.h
├── imagenes/
│   └── pam8302a.jpg
├── LICENSE
└── README.md
```

- [Ampli8302](./Ampli8302/) Contiene la clase `Ampli8302a`, con una carpeta por placa. En cada una, el `.h` declara la clase y el `.cpp` tiene el código de sus métodos
- [imagenes](./imagenes/) Imágenes usadas en este README
- [LICENSE](./LICENSE) Licencia del repositorio
- `README.md` Este archivo, reúne la información de [Hardware](#hardware), [Software](#software) y [Uso](#uso)

## Uso

La clase solo controla el pin `SD`: enciende y silencia el amplificador. **No genera audio ni cambia el volumen**, el audio llega aparte a `A+`

`SD` se activa en bajo, es decir:

| Estado de `SD` | Amplificador | Método |
| :--- | :--- | :--- |
| Alto (`true`) | Encendido, suena | `encender()` |
| Bajo (`false`) | Suspendido, no suena | `silenciar()` |

<details>
<summary><h3>Archivos</h3></summary>

Copia a tu proyecto los dos archivos (`.h` y `.cpp`) de la carpeta de tu placa. La clase se llama igual en las tres

| Placa | Carpeta | SDK |
| :--- | :--- | :--- |
| Raspberry Pi Pico | [Ampli8302/pico](./Ampli8302/pico/) | Pico SDK |
| Daisy Seed | [Ampli8302/daisy_seed](./Ampli8302/daisy_seed/) | libDaisy |
| Daisy Pod | [Ampli8302/daisy_pod](./Ampli8302/daisy_pod/) | libDaisy |

</details>

<details>
<summary><h3>Como conectar</h3></summary>

| PAM8302A | Raspberry Pi Pico | Daisy Seed | Daisy Pod |
| :--- | :--- | :--- | :--- |
| `VIN` | `3V3(OUT)` (pin 36) | `3V3 Digital` (pin 38) | `3V3 Digital` |
| `GND` | `GND` | `DGND` (pin 40) | `GND` |
| `A+` | Salida de audio de un DAC externo | `Audio Out 1` (pin 18) | Punta (izquierdo) de la salida de línea |
| `A-` | `GND` del DAC | `AGND` (pin 20) | Malla (GND) de la salida de línea |
| `SD` | GPIO libre, por ejemplo `GP15` (pin 20) | GPIO libre, por ejemplo `D7` (pin 8) | `D7` a `D12`, `D16` o `D22` |
| `+` y `-` | Parlante | Parlante | Parlante |

- **Raspberry Pi Pico:** no tiene DAC, elige uno en [Opciones DAC](#opciones-dac). El MAX98357A no sirve acá porque ya reemplaza al PAM8302A
- **Daisy Seed:** une `AGND` y `DGND`
- **Daisy Pod:** los pines de la tabla son los que la placa deja libres, los demás ya están ocupados por sus botones, luces y perillas

</details>

<details>
<summary><h3>Sugerencias</h3></summary>

- Si usas `SD`, alimenta el módulo con 3.3V. `SD` tiene una resistencia hacia arriba (pull-up) que probablemente va a `VIN`, así que con 5V ese pin podría recibir más de los 3.3V del GPIO. Si necesitas 5V, mide antes el voltaje de `SD` con el GPIO desconectado
- Revisa cuánta corriente puede entregar el pin de 3.3V de tu placa. Un parlante de 8Ω consume menos que uno de 4Ω, no uses uno de menos de 4Ω
- Usa solo un canal de audio. No unas directamente izquierdo y derecho
- Parte con el potenciómetro del módulo bajo y sube de a poco
- Llama a `iniciar()` lo antes posible en `main`. Antes de eso el pull-up puede mantener el amplificador encendido y sonar un "pop"
- Para evitar el "pop" al apagar el proyecto, llama a `silenciar()` antes de cortar la energía
- `silenciar()` y `alternar()` no bajan el volumen de a poco, cortan el sonido de una vez

</details>

<details>
<summary><h3>Como usar la clase en el código</h3></summary>

1. Crea el objeto con el pin conectado a `SD`
2. Llama a `iniciar()` una vez. En Daisy siempre después de `hw.Init()`. Espera 10 ms, como sugiere la hoja de datos, y deja el amplificador encendido
3. Usa `encender()`, `silenciar()` o `alternar()` cuando lo necesites
4. Lee `encendido` para saber el estado, pero no lo cambies a mano: eso no mueve el pin

#### Raspberry Pi Pico

```cpp
#include "pico/stdlib.h"
#include "Ampli8302a.h"

Ampli8302a ampli(15); // GPIO 15 conectado a SD

int main()
{
    ampli.iniciar(); // queda encendido

    while(true)
    {
        sleep_ms(2000);
        ampli.alternar(); // silencia y enciende cada 2 segundos
    }
}
```

En `CMakeLists.txt` agrega el `.cpp` y enlaza `pico_stdlib`

```cmake
add_executable(mi_proyecto
    main.cpp
    Ampli8302a.cpp
)
target_link_libraries(mi_proyecto pico_stdlib)
```

#### Daisy Seed

```cpp
#include "daisy_seed.h"
#include "Ampli8302a.h"

using namespace daisy;

DaisySeed  hw;
Ampli8302a ampli(seed::D7); // D7 conectado a SD

int main(void)
{
    hw.Init();
    ampli.iniciar(); // queda encendido

    while(1)
    {
        System::Delay(2000);
        ampli.alternar(); // silencia y enciende cada 2 segundos
    }
}
```

#### Daisy Pod

```cpp
#include "daisy_pod.h"
#include "Ampli8302a.h"

using namespace daisy;

DaisyPod   hw;
Ampli8302a ampli(seed::D7); // D7 conectado a SD

int main(void)
{
    hw.Init();
    ampli.iniciar(); // queda encendido

    while(1)
    {
        hw.ProcessDigitalControls();

        if(hw.button1.RisingEdge())
        {
            ampli.alternar(); // silencia o enciende con el boton 1
        }

        System::Delay(1);
    }
}
```

En Daisy Seed y Daisy Pod agrega el `.cpp` en el `Makefile`

```makefile
CPP_SOURCES = main.cpp Ampli8302a.cpp
```

</details>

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

- `A-` Comunmente conectado a `GND`

- `SD` Shutdown y se encarga de desconectar la placa o hacerla entrar en modo suspención si se conecta a un GPIO. Si se conecta a `GND` el amplificador se apaga. En caso de no querer usarla se conecta a `VIN`

- `+` Una de las señales que se conecta al parlante

- `-` La otra señal entregada por el parlante. Es **importante** no conectar a `GND`, ya que los amplificadores de clase D entregan señales balanceadas

<br>

## Software

Esta clase esta considera para ser usada en C++ y agilizar el flujo de trabajo, es realizada por mi (Cami Ramírez `Estrabismx`) con ayuda de Claude Code

### atributos

- `pinSD` a que GPIO se conecto, solo si es necesario, si no conectar `SD` a `VIN`
- `bool encendido` Indica si esta encendido el ampli

### Constructor

`Ampli8302a(int nuevoPinSD)` Para habilitar el constructor debe indicarse el pin conectado a `SD`. En Daisy el tipo es `Pin` en vez de `int`

### metodos

- `void iniciar()` Configura `pinSD` como salida digital y deja el amplificar en un estado inicial encendido

- `void encender()` Pone el `pinSD` en `true` para activar el sonido y actualiza `encendido = true`
- `void silenciar` El `pinSD` queda apagado y mutea el parlante para ahorrar batería o demás
- `void alternar` Alterna entre encendido y apagado en caso de querer usar un botón
