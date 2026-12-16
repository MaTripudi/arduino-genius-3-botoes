# 🔴🟡🟢🔵 Genius com Multiplexação de Pinos — Arduino

Protótipo de jogo da memória inspirado no **Genius** para **Arduino UNO**, utilizando **multiplexação de pinos** para economizar portas digitais, botão dedicado para iniciar/reiniciar e feedback sonoro via **buzzer**.

## Como funciona

1. Com o jogo em espera, pressione o **botão Iniciar** (`D5`) para começar uma nova partida.
2. A cada rodada, o código sorteia um novo passo (de 0 a 2) e adiciona à sequência.
3. O Arduino exibe a sequência alternando os pinos de cor para saída (`OUTPUT`) e tocando frequências distintas no buzzer (`300 Hz`, `400 Hz` e `500 Hz`), retornando os pinos para `INPUT_PULLUP` em seguida.
4. Na sua vez, pressione os botões na mesma ordem exibida. O código aplica *debounce* e aguarda soltar o botão para evitar cliques duplicados.
5. Se errar (ou pressionar o botão de iniciar no meio da rodada), toca o som de *game over*, pisca os pinos e encerra a partida para um novo início.

## Componentes

- 1x Arduino UNO (ou compatível)
- 4x Push buttons (3 para as cores/passos + 1 para iniciar/reiniciar)
- 1x Buzzer
- LEDs e resistores (conforme a montagem utilizada no circuito)
- Protoboard e jumpers

## Pinagem

| Componente | Pino | Observação |
| :--- | :--- | :--- |
| Botões / Saídas de Cor (x3) | `D2`, `D3`, `D4` | Alternam entre `INPUT_PULLUP` (leitura) e `OUTPUT` (sinal) |
| Botão Iniciar / Reiniciar | `D5` | Configurado com `INPUT_PULLUP` (outro lado no `GND`) |
| Buzzer | `D9` | Saída de áudio (`tone()`) |

## Como executar

1. Abra o arquivo `genius_multiplexado/genius_multiplexado.ino` na **Arduino IDE**.
2. Selecione a placa **Arduino Uno** e a porta serial correspondente.
3. Faça o **Upload** para a placa e aperte o botão em `D5` para jogar.

## Montagem do circuito

![Circuito do Genius na protoboard](docs/circuito.png)
