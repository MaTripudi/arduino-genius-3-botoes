// Configurações de Pinos
const int pinosCores[] = {2, 3, 4}; // Pinos compartilhados (botões / LEDs via multiplexação)
const int pinoIniciar = 5;          // Botão para iniciar/reiniciar o jogo
const int pinoBuzzer = 9;           // Pino do buzzer

// Variáveis do Jogo
int sequencia[100];
int rodada = 0;
bool jogoAtivo = false;

void setup() {
  pinMode(pinoIniciar, INPUT_PULLUP);
  pinMode(pinoBuzzer, OUTPUT);

  for (int i = 0; i < 3; i++) {
    pinMode(pinosCores[i], INPUT_PULLUP);
  }

  randomSeed(analogRead(A0));
}

void loop() {
  if (!jogoAtivo) {
    if (digitalRead(pinoIniciar) == LOW) {
      delay(500);
      iniciarNovoJogo();
    }
    return;
  }

  adicionarCor();
  mostrarSequencia();
  verificarJogada();

  delay(800);
}

void iniciarNovoJogo() {
  rodada = 0;
  jogoAtivo = true;
  for (int i = 0; i < 3; i++) {
    tone(pinoBuzzer, 800, 100);
    delay(150);
  }
  delay(500);
}

void adicionarCor() {
  sequencia[rodada] = random(0, 3);
  rodada++;
}

void mostrarSequencia() {
  for (int i = 0; i < rodada; i++) {
    int cor = sequencia[i];

    pinMode(pinosCores[cor], OUTPUT);
    digitalWrite(pinosCores[cor], HIGH);
    tone(pinoBuzzer, 300 + (cor * 100), 400);
    delay(400);

    digitalWrite(pinosCores[cor], LOW);
    // Pequena pausa antes de voltar para entrada para estabilizar o pino
    delay(10);
    pinMode(pinosCores[cor], INPUT_PULLUP);
    delay(200);
  }
}

void verificarJogada() {
  for (int i = 0; i < rodada; i++) {
    int botaoPressionado = esperarBotao();

    if (botaoPressionado == -1 || botaoPressionado != sequencia[i]) {
      gameOver();
      return;
    }

    // Feedback visual e sonoro do botão pressionado
    pinMode(pinosCores[botaoPressionado], OUTPUT);
    digitalWrite(pinosCores[botaoPressionado], HIGH);
    tone(pinoBuzzer, 300 + (botaoPressionado * 100), 200);
    delay(250);
    digitalWrite(pinosCores[botaoPressionado], LOW);
    delay(10);
    pinMode(pinosCores[botaoPressionado], INPUT_PULLUP);

    // Pausa extra para evitar leitura dupla no mesmo clique
    delay(100);
  }
}

int esperarBotao() {
  // Limpa qualquer leitura espúria antes de aguardar o clique
  delay(50);

  while (true) {
    if (digitalRead(pinoIniciar) == LOW) return -1;

    for (int i = 0; i < 3; i++) {
      if (digitalRead(pinosCores[i]) == LOW) {
        delay(80); // Debounce para estabilizar o contato

        if (digitalRead(pinosCores[i]) == LOW) {
          // Aguarda soltar para registrar apenas um clique por acionamento
          while (digitalRead(pinosCores[i]) == LOW) {
            delay(10);
          }
          return i;
        }
      }
    }
  }
}

void gameOver() {
  // Sequência sonora de derrota
  tone(pinoBuzzer, 300, 250); delay(300);
  tone(pinoBuzzer, 250, 250); delay(300);
  tone(pinoBuzzer, 200, 250); delay(300);
  tone(pinoBuzzer, 150, 800); delay(800);

  // Pisca os pinos de cor ao encerrar a partida
  for (int i = 0; i < 3; i++) {
    for (int p = 0; p < 3; p++) {
      pinMode(pinosCores[p], OUTPUT);
      digitalWrite(pinosCores[p], HIGH);
    }
    delay(150);
    for (int p = 0; p < 3; p++) {
      digitalWrite(pinosCores[p], LOW);
      pinMode(pinosCores[p], INPUT_PULLUP);
    }
    delay(150);
  }

  rodada = 0;
  jogoAtivo = false;
}