<!-- doc-id: validation-checklist -->
<!-- language: ES -->
<!-- content-revision: 3 -->

# Lista de Validación

<!-- section: build-startup -->
## Compilación y arranque

- [ ] Compila para Arduino Uno R3 en Wokwi web.
- [ ] Se resuelven todas las dependencias de `libraries.txt`.
- [ ] Se registra el uso de flash y de SRAM estática.
- [ ] El puerto serie abre a 115200 baud.
- [ ] Se registran exactamente 11 tareas.
- [ ] La TFT y el OLED se inicializan.
- [ ] El LED amarillo muestra el latido.
- [ ] El LED naranja vuelve a HIGH después del arranque.

<!-- section: blue-leds -->
## LED azules

- [ ] Los LED 1 a 6 parpadean.
- [ ] Cada uno sigue asociado a su propio callback.
- [ ] El intervalo inicial es de 500 ms.
- [ ] Funcionan con 125, 250, 500, 1000, 2000 y 4000 ms.
- [ ] Se respetan los límites inferior y superior.

<!-- section: buttons -->
## Pulsadores

- [ ] El pulsador principal controla el LED verde después del antirrebote.
- [ ] La pulsación y la liberación generan eventos únicos.
- [ ] Los pulsadores de intervalo producen un cambio por pulsación.
- [ ] Mantener pulsado un pulsador de intervalo no repite la acción.
- [ ] El antirrebote no contiene ningún `delay()`.

<!-- section: scheduler -->
## Planificador

- [ ] El latido en A3 permanece visible.
- [ ] `PASS/s` se actualiza.
- [ ] `MAX CALLBACK` se actualiza.
- [ ] `MAX LATE` se actualiza.
- [ ] `OVR` es observable.
- [ ] El sistema atraviesa `65535 ms -> 0 ms` sin detenerse ni ejecutar tareas en ráfaga.

<!-- section: tft -->
## TFT

- [ ] Usa D9/D10/D11/D13 con SPI por software.
- [ ] Muestra los dos gráficos.
- [ ] Muestra intervalo, pulsador, BUSY, RAM, PASS, CBMAX, LATE, OVR y RAM LOW.
- [ ] La consola circular de eventos funciona.
- [ ] Los valores sin cambios no se redibujan continuamente.
- [ ] No hay `fillScreen()` durante la operación normal.

<!-- section: oled -->
## OLED

- [ ] Usa A4/SDA y A5/SCL.
- [ ] La dirección es `0x3C`.
- [ ] Muestra el resumen de diagnóstico.
- [ ] Se actualiza aproximadamente a 1 Hz.
- [ ] La ausencia del OLED no detiene la aplicación.

<!-- section: indicators -->
## Indicadores

- [ ] D12 controla el LED naranja.
- [ ] Naranja HIGH = pantallas inactivas, LOW = operación instrumentada de pantalla.
- [ ] A3 controla el latido amarillo.
- [ ] El LED `L` en D13 puede reflejar el reloj de la TFT sin que se considere un error.

<!-- section: sram -->
## SRAM

Registrar:

```text
SRAM estática compilada:
SRAM FREE inicial:
RAM LOW:
```

- [ ] RAM LOW permanece >= 400 bytes.
- [ ] Preferentemente, RAM LOW permanece >= 512 bytes.
- [ ] No hay una pérdida progresiva sin explicación.

<!-- section: integrated-stress -->
## Prueba de estrés integrada

- [ ] Intervalo de 125 ms con TFT, OLED y puerto serie activos.
- [ ] Uso rápido de los tres pulsadores.
- [ ] Cambios repetidos 125 <-> 4000 ms.
- [ ] Suficientes eventos para dar la vuelta a la consola.
- [ ] Al menos 15 minutos sin reinicio ni bloqueo.
- [ ] El puerto serie sigue siendo utilizable bajo carga gráfica.
- [ ] El latido permanece continuo.
- [ ] `Restarted by the watchdog` nunca aparece durante la ejecución.

<!-- section: result-record -->
## Registro del resultado

Fecha:

Versión/commit:

URL de Wokwi:

Flash usada:

SRAM estática:

RAM LOW:

MAX CALLBACK:

MAX LATE:

OVR:

Notas:
