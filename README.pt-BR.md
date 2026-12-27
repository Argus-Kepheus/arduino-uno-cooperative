# Arduino Uno Cooperative

[English](README.md) · **Português** · [Español](README.es.md)

![Circuito simulado: Arduino Uno R3, seis LEDs azuis, LED verde, três botões, LED laranja de atividade dos displays, LED amarelo de heartbeat do escalonador, OLED SSD1306 e TFT ILI9341](report/figures/front-cover.png)

Multitarefa cooperativa em um Arduino Uno R3 (ATmega328P) sem RTOS, threads ou
`delay()`. Um pequeno escalonador estático escrito em C++ executa 11 tarefas em
ritmos diferentes, em 2 KiB de SRAM, e mede os próprios tempos enquanto funciona.

O projeto nasceu do [`esp32-asyncio`](https://github.com/Argus-Kepheus/esp32-asyncio),
que explora a mesma ideia com MicroPython e `asyncio` em um ESP32.

**Experimente no navegador, sem nenhum hardware:** <https://wokwi.com/projects/472743544463123457>

<!-- section: highlights -->
## O que ele mostra

- Seis tarefas de LED independentes, com um intervalo comum que muda durante a
  execução.
- Três botões com debounce não bloqueante.
- Um painel na TFT ILI9341 e um OLED SSD1306 atualizados em pequenas etapas, para
  que o desenho não segure as outras tarefas durante um redesenho completo.
- Métricas ao vivo nos dois displays e na serial: tempo ocupado, SRAM livre,
  passagens do escalonador por segundo, callback mais longo, atraso e liberações
  perdidas.
- Reinício automático pelo watchdog de hardware se uma tarefa nunca retornar.
- Funcionamento correto quando o relógio de 16 bits em milissegundos dá a volta.

<!-- section: reuse -->
## O que você pode reaproveitar

Tudo está dedicado ao domínio público (CC0). Você pode copiar qualquer parte para
o seu projeto, inclusive comercial, sem pedir autorização nem dar crédito.

| Se você precisa de | Copie |
|---|---|
| Um escalonador cooperativo | `cooperative_scheduler.h`, `avr_contracts.h`, `project_config.h` |
| Debounce de botões não bloqueante | `button_debounce.h` (nenhum outro arquivo do projeto) |
| Mínimo real de SRAM livre (marca máxima da pilha) | `stack_monitor.h` (nenhum outro arquivo do projeto) |
| Reinício automático após um travamento | `watchdog.h`, `project_config.h` |
| Métricas de execução | `metrics.h`, `stack_monitor.h` e os três arquivos do escalonador |
| Testes isolados de cada parte do circuito | os sketches em [`diagnostics/`](diagnostics/README.md) |

Um sketch completo que usa apenas o escalonador:

```cpp
#include "cooperative_scheduler.h"

CooperativeScheduler scheduler;

void blink() { digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN)); }
void report() { Serial.println(scheduler.maxLateMs()); }

void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  scheduler.add(blink, 500);    // every 500 ms
  scheduler.add(report, 1000);  // every 1000 ms
}

void loop() { scheduler.execute(); }
```

A capacidade é de 11 tarefas; para ajustá-la, altere `SCHEDULER_MAX_TASKS` na sua
cópia de `avr_contracts.h`. Os períodos devem ser menores que 32768 ms. Uma tarefa
deve retornar rapidamente, porque a próxima só começa quando ela termina.

<!-- section: quick-start -->
## Execução rápida

1. Abra a [simulação no Wokwi](https://wokwi.com/projects/472743544463123457) e inicie-a. Para usar um projeto
   seu, importe `diagram.json`, `sketch.ino`, os arquivos `.h` e `libraries.txt`
   em um projeto Arduino Uno.
2. Pressione o botão principal: o LED verde fica aceso enquanto ele estiver
   pressionado.
3. Use os outros dois botões para diminuir ou aumentar o intervalo dos seis LEDs
   azuis.
4. Acompanhe as métricas na TFT, no OLED e no monitor serial (115200 baud).

Para hardware real, siga a [pinagem](docs/PT/pinout.md).

<!-- section: documentation -->
## Documentação

A documentação completa está disponível em [inglês](docs/EN/README.md),
[português](docs/PT/README.md) e [espanhol](docs/ES/README.md):

- [Especificação técnica](docs/PT/technical-specification.md)
- [Arquitetura do firmware](docs/PT/architecture.md)
- [Escalonador cooperativo](docs/PT/scheduler.md)
- [Displays](docs/PT/displays.md)
- [Pinagem](docs/PT/pinout.md)
- [Checklist de validação](docs/PT/validation-checklist.md)

Há também um [relatório técnico em português](report/relatorio.pdf) (PDF).

<!-- section: layout -->
## Estrutura do repositório

| Caminho | Conteúdo |
|---|---|
| `sketch.ino` e `*.h` | Firmware Arduino/C++ |
| `config/` | Configuração canônica de hardware, runtime, AVR e toolchain |
| `project_config.h`, `avr_contracts.h` | Cabeçalhos gerados; edite `config/` em vez deles |
| `diagram.json` | Circuito do Wokwi |
| `libraries.txt` | Lista gerada de bibliotecas do Wokwi |
| `tools/` | Geradores, validador e build reproduzível |
| `diagnostics/` | Sketches manuais para o simulador ou uma placa real |
| `tests/` | Testes automatizados que rodam no computador |
| `docs/` | Documentação em inglês, português e espanhol |
| `report/` | Relatório técnico (LaTeX e PDF) |
| `roadmap/` | Melhorias planejadas |

<!-- section: build -->
## Build reproduzível

As versões do Arduino CLI, do core AVR e das bibliotecas estão fixadas em
`config/toolchain.json`. Com essa versão do Arduino CLI instalada:

```text
python tools/build_firmware.py
```

O resultado vai para `build/`, e `sketch.ino` permanece inalterado.

<!-- section: checks -->
## Verificações e testes

Os scripts e testes usam somente a biblioteca padrão do Python:

```text
python -m unittest discover -s tests -p "test_*.py" -v
python tools/validate_repository.py
```

Eles conferem a configuração, os arquivos gerados, os contratos do firmware, o
circuito e a consistência entre os três idiomas. O workflow do GitHub Actions
`.github/workflows/repository-validation.yml` executa as mesmas verificações e
compila o firmware; ele é iniciado somente à mão (`workflow_dispatch`).

Essas verificações não comprovam o comportamento no Wokwi nem em uma placa real.
Para isso, use a [checklist de validação](docs/PT/validation-checklist.md).

<!-- section: limitations -->
## Limitações

- O acesso rápido às portas é validado somente para o ATmega328P.
- As tarefas são cooperativas: uma tarefa lenta atrasa todas as outras.
- O código prioriza legibilidade e observabilidade em vez de desempenho máximo.
  Veja os [trabalhos futuros](docs/PT/technical-specification.md#11-trabalhos-futuros).

<!-- section: license -->
## Licença

[CC0 1.0 Universal](LICENSE): domínio público, sem garantia.

<!-- section: roadmap -->
## Roadmap

As refatorações e melhorias planejadas ficam em [`roadmap/`](roadmap/README.md).
