<!-- doc-id: architecture -->
<!-- language: PT -->
<!-- content-revision: 8 -->

# Arquitetura do Firmware

<!-- section: overview -->
## Visão geral

O firmware possui um único fluxo físico de execução. `loop()` chama
continuamente `scheduler.execute()`, que percorre uma tabela estática de tarefas
e executa apenas callbacks prontos.

```text
loop()
  |
  v
CooperativeScheduler::execute()
  |
  +-- blinkLed1 ... blinkLed6
  +-- scanButtons
  +-- sampleMetrics
  +-- serviceDisplays
  +-- printStatus
  +-- schedulerHeartbeat
```

Nenhuma tarefa possui pilha própria e nenhuma tarefa normal preempta outra.
Interrupções usadas internamente pelo core Arduino continuam existindo para
recursos como temporização e UART, mas não constituem a arquitetura da
aplicação.

<!-- section: layers -->
## Camadas

- **Aplicação (`sketch.ino`)**: inicialização, composição e lógica funcional.
- **Escalonamento (`cooperative_scheduler.h`)**: deadlines, chamada de callbacks,
  atraso, overrun e passagens.
- **Entradas (`button_debounce.h`)**: debounce e eventos de borda.
- **Instrumentação (`metrics.h`)**: APP BUSY, SRAM, PASS/s, MAX CALLBACK,
  MAX LATE e OVR.
- **Memória (`stack_monitor.h`)**: preenche a SRAM livre com um padrão na
  inicialização e conta o que a pilha nunca sobrescreveu.
- **Recuperação (`watchdog.h`)**: watchdog de hardware, renovado uma vez por
  passagem do escalonador.
- **Apresentação**: `display_activity.h`, `oled_status.h` e `tft_dashboard.h`.
- **Configuração canônica**: `config/*.json` mantém fatos de hardware, runtime,
  AVR e toolchain; headers gerados expõem apenas os valores de compilação
  necessários ao firmware.
- **Fronteira de build**: `tools/build_firmware.py` cria um sketch Arduino
  válido em staging e renderiza um profile isolado e pinado antes de invocar o
  Arduino CLI.
- **Testes host automatizados**: `tests/` executa regressões CPython apenas com
  biblioteca padrão para geradores, contratos semânticos da documentação e
  fronteiras de source.
- **Integração contínua**: `.github/workflows/repository-validation.yml`
  executa verificações dos artefatos gerados, testes host, validação do
  repositório e uma compilação real e isolada do Arduino Uno. O workflow é
  somente manual (`workflow_dispatch`).

<!-- section: blue-leds -->
## Independência dos seis LEDs

Os seis callbacks `blinkLed1` ... `blinkLed6` são deliberadamente separados.
Uma única tarefa atualizando todos os LEDs seria mais compacta, porém retiraria
do experimento a observação de seis entidades temporais independentes.

<!-- section: display-pipeline -->
## Pipeline visual

`serviceDisplays` desenha em unidades de um caractere, uma coluna de gráfico ou
uma linha do OLED. Em cada liberação, desenha unidades até gastar o tempo definido
em `config/runtime.json` e então retorna, para que as outras tarefas executem.
Ao surgir nova amostra de métricas, o firmware a congela em `displaySnapshot` e
percorre estas etapas:

```text
STAGE_BUSY_GRAPH  one column of the APP BUSY graph
STAGE_RAM_GRAPH   one column of the SRAM graph
STAGE_FIELDS      nine numeric fields, one character at a time
STAGE_OLED        eight OLED rows, one row at a time
```

Campos inalterados são pulados. A amostra só é considerada exibida depois de todas
as etapas, o que evita misturar amostras diferentes na mesma atualização visual.
Uma linha de evento pode ser desenhada entre duas amostras; assim, o console e as
métricas não bloqueiam um ao outro.

<!-- section: event-console -->
## Console de eventos

Eventos são colocados em fila circular estática. Quando a fila está cheia, o
evento mais antigo é descartado. Não são usados `String`, `malloc` ou listas
dinâmicas.

<!-- section: fault-isolation -->
## Isolamento de falhas

OLED ausente não deve impedir LEDs, botões, escalonador, TFT ou serial. O serial
permanece o canal diagnóstico principal.

Se um callback nunca retornar, o watchdog de hardware reinicia a placa. Ele é
ligado no fim de `setup()`, porque o desenho inicial da TFT leva vários segundos,
mais que o limite. Uma falha durante `setup()`, portanto, não fica coberta.
Depois do reinício, a serial mostra `Restarted by the watchdog`, a menos que um
bootloader apague antes a causa do reset. O bootloader do Uno que acompanha o core
do Arduino faz isso: a placa se recupera, mas a mensagem não aparece.

<!-- section: evolution-policy -->
## Política de evolução

A versão-base prioriza clareza, observabilidade, baixo uso de SRAM e builds
reproduzíveis. A raiz mantém `sketch.ino` por compatibilidade com o Wokwi,
enquanto a compilação pelo Arduino CLI ocorre a partir de um sketch temporário
em staging cujo arquivo principal possui o mesmo nome da pasta, conforme a
especificação de sketches Arduino.

Versões do core/plataforma e das bibliotecas ficam pinadas em
`config/toolchain.json`. Otimizações agressivas de runtime permanecem
separadas para permitir comparações futuras.
