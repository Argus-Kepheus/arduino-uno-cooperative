<!-- doc-id: displays -->
<!-- language: ES -->
<!-- content-revision: 5 -->

# Subsistema de Pantallas

<!-- section: strategy -->
## Estrategia

La arquitectura fija la alternativa A:

- **ILI9341**: interfaz visual principal;
- **SSD1306**: panel de diagnóstico compacto.

<!-- BEGIN GENERATED: display-summary -->
| Pantalla | Interfaz | Conexiones canónicas | Geometría / temporización |
|---|---|---|---|
| ILI9341 | SPI por software | D/C D9, CS D10, MOSI D11, SCK D13 | 240×320 nativo; rotación 1 -> 320×240 lógico; alimentación 5 V |
| SSD1306 | I2C (hardware) | SDA A4, SCL A5 | 128×64; dirección 0x3C; 400 kHz; actualización 1000 ms; alimentación 5 V |
<!-- END GENERATED: display-summary -->

<!-- section: ili9341 -->
## ILI9341

La TFT usa el SPI por software resumido arriba, lo que reserva el pin MISO de
hardware para el LED naranja de actividad.

Para compensar el costo de CPU, el firmware:

- no mantiene un framebuffer de la TFT;
- no usa `fillScreen()` durante la operación normal;
- avanza cada gráfico solo una columna por muestra;
- dibuja un carácter, columna de gráfico o fila del OLED por vez, dentro de un
  límite de tiempo;
- envía cada carácter a la TFT como un solo bloque, y no punto por punto;
- guarda en caché los campos de texto y no redibuja valores sin cambios;
- limita la consola a una cola circular fija.

<!-- section: ssd1306 -->
## SSD1306

El OLED usa la configuración de I2C de hardware resumida arriba. La biblioteca
`SSD1306Ascii` evita reservar un framebuffer de 1024 bytes y mantiene un panel
de diagnóstico compacto.

<!-- section: visual-snapshot -->
## Instantánea visual

Una muestra de métricas se copia en `displaySnapshot`. Todas las etapas de un
mismo ciclo usan esa copia inmutable; las muestras más nuevas esperan a que
termine el ciclo.

<!-- section: display-activity-led -->
## LED naranja

El indicador de actividad está en HIGH cuando el subsistema de pantallas está
lógicamente inactivo y en LOW dentro de las operaciones delimitadas por
`busyBegin()`/`busyEnd()`. Su pin actual pertenece a `config/hardware.json`; es
un indicador de software, no un analizador de bus.

<!-- section: builtin-led -->
## LED L

El pin de reloj de la TFT también controla el LED `L` de la placa; por eso, la
actividad del reloj puede ser visible en el LED integrado. La relación actual de
pines se genera a partir de la configuración canónica de hardware.

<!-- section: functional-priority -->
## Prioridad funcional

Si hay presión de recursos, la prioridad es mantener el planificador, los
pulsadores, los LED y el puerto serie. La interfaz visual debe simplificarse
antes de comprometer esas funciones.
