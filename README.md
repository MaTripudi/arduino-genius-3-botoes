# Genius 3 Botões com Arduino

Protótipo de um jogo da memória inspirado no clássico **Genius**, desenvolvido para **Arduino UNO** utilizando **3 botões**, **1 buzzer** (para diferenciar os passos pelos sons) e **2 LEDs** (verde para avanço de fase e vermelho para erro).

## Como o jogo funciona

1. A cada rodada, o Arduino sorteia um dos 3 botões e adiciona à sequência.
2. O sistema reproduz a sequência tocando a nota musical correspondente de cada botão e piscando o **LED verde**.
3. O jogador deve repetir a sequência pressionando os botões na mesma ordem.
4. **Acertou:** o **LED verde** sinaliza a passagem de fase com um som de confirmação e a sequência aumenta em 1 passo.
5. **Errou:** o **LED vermelho** acende acompanhado de um som grave e o jogo reinicia do nível 1.

## Componentes utilizados

- 1x Arduino UNO (ou compatível)
- 3x Push buttons (botões táteis)
- 1x LED verde
- 1x LED vermelho
- 2x Resistores de 220 Ω (para os LEDs)
- 1x Buzzer
- Protoboard e jumpers

## Pinagem

| Componente | Pino no Arduino | Observações |
| :--- | :--- | :--- |
| Botão 1 (Dó - 262 Hz) | `D2` | Configurado com `INPUT_PULLUP` (outro lado no `GND`) |
| Botão 2 (Mi - 330 Hz) | `D3` | Configurado com `INPUT_PULLUP` (outro lado no `GND`) |
| Botão 3 (Sol - 392 Hz) | `D4` | Configurado com `INPUT_PULLUP` (outro lado no `GND`) |
| LED Verde | `D8` | Com resistor de 220 Ω em série e cátodo no `GND` |
| LED Vermelho | `D9` | Com resistor de 220 Ω em série e cátodo no `GND` |
| Buzzer | `D10` | Positivo no `D10` e negativo no `GND` |

## Como executar

1. Monte o circuito na protoboard conforme a tabela de pinagem.
2. Abra o arquivo `genius_3_botoes/genius_3_botoes.ino` na **Arduino IDE**.
3. Selecione a placa **Arduino Uno** e a porta serial correspondente (ex.: `/dev/ttyUSB0` ou `/dev/ttyACM0` no Linux).
   > **Nota no Linux:** caso ocorra erro de permissão na porta serial, adicione seu usuário ao grupo `dialout` (`sudo usermod -a -G dialout $USER`) e reinicie a sessão.
4. Clique em **Upload** para enviar o código à placa.
