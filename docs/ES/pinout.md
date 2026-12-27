<!-- doc-id: pinout -->
<!-- language: ES -->
<!-- content-revision: 2 -->

# Asignación Oficial de Pines

<!-- BEGIN GENERATED: pin-map -->
| Pin | Función |
|---|---|
| D0 / RX | recepción serie |
| D1 / TX | transmisión serie |
| D2 | LED azul 1 |
| D3 | LED azul 2 |
| D4 | LED azul 3 |
| D5 | LED azul 4 |
| D6 | LED azul 5 |
| D7 | LED azul 6 |
| D8 | LED verde |
| D9 | TFT D/C |
| D10 | TFT CS |
| D11 | TFT MOSI — SPI por software |
| D12 | LED naranja de actividad de las pantallas |
| D13 | TFT SCK — SPI por software + LED L integrado |
| A0 | pulsador principal |
| A1 | disminuir intervalo |
| A2 | aumentar intervalo |
| A3 | LED amarillo de latido del planificador |
| A4 / SDA | OLED SDA |
| A5 / SCL | OLED SCL |
<!-- END GENERATED: pin-map -->

<!-- section: tft -->
## TFT

Los pines de señal canónicos se generan en el mapa de arriba. La TFT es solo de
escritura y usa SPI por software, por lo que el pin MISO de hardware queda
disponible para el indicador de actividad de las pantallas.

<!-- section: display-activity-led -->
## LED naranja de actividad de las pantallas

Significado lógico:

```text
HIGH -> subsistema de pantallas inactivo
LOW  -> operación instrumentada de pantalla en curso
```

Su pin actual se genera en el mapa de arriba. El indicador no pretende
reproducir cada transición eléctrica de los buses.

<!-- section: builtin-led -->
## LED L integrado

El pin usado como SCK de la TFT también controla el LED `L` de la placa; por
eso, la actividad del reloj de la pantalla puede verse en él. Es un efecto
esperado y el pin actual se genera arriba.

<!-- section: oled -->
## OLED

Los pines SDA/SCL canónicos se generan arriba. La dirección, la frecuencia del
bus y la alimentación pertenecen a `config/hardware.json` y se resumen en
[`displays.md`](displays.md).

<!-- section: buttons -->
## Pulsadores

Los tres pulsadores de la aplicación usan `INPUT_PULLUP` y se conectan a GND al
pulsarlos. Sus pines y funciones actuales se generan arriba.

<!-- section: uart -->
## UART

Los pines indicados arriba quedan reservados exclusivamente para la
comunicación serie.
