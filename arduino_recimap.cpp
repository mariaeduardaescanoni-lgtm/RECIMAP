#include "SerialMP3Player.h"

// Mesma ligação que acabou de funcionar no teste:
// TX do módulo MP3 -> Pino 7 do Arduino
// RX do módulo MP3 -> Pino 8 do Arduino
#define TX 7
#define RX 8

SerialMP3Player mp3(RX, TX);

// Pinos dos 4 botões na protoboard
const uint8_t PINO_BOTOES[4] = {2, 3, 4, 5};

// Nomes para acompanhar no Monitor Serial
const char* NOME_ESTRUTURAS[4] = {
  "Estrutura 1",
  "Estrutura 2",
  "Estrutura 3",
  "Estrutura 4"
};

// Controle de clique único e filtro de mau contato (debounce)
bool estadoAnterior[4] = {HIGH, HIGH, HIGH, HIGH};
unsigned long ultimoTempoClique[4] = {0, 0, 0, 0};
const unsigned long DEBOUNCE_DELAY = 80; // 80 ms

void setup() {
  mp3.showDebug(1);       // Mostra no Monitor Serial a resposta do módulo

  Serial.begin(9600);
  mp3.begin(9600);

  // Configura os 4 botões com resistor interno (solto = HIGH, apertado = LOW)
  for (uint8_t i = 0; i < 4; i++) {
    pinMode(PINO_BOTOES[i], INPUT_PULLUP);
  }

  Serial.println("Inicializando Mapa Tatil - Marco Zero...");
  delay(500);

  mp3.sendCommand(CMD_SEL_DEV, 0, 2); // Seleciona o cartão MicroSD
  delay(500);

  mp3.setVol(30); // Define o volume no máximo (30) logo ao ligar
  delay(200);

  Serial.println("Sistema pronto! Pressione os botoes de 1 a 4.");
}

void loop() {
  unsigned long agora = millis();

  for (uint8_t i = 0; i < 4; i++) {
    bool leituraAtual = digitalRead(PINO_BOTOES[i]);

    // Dispara apenas no momento em que o botão é pressionado (HIGH -> LOW)
    if (leituraAtual == LOW && estadoAnterior[i] == HIGH && (agora - ultimoTempoClique[i] > DEBOUNCE_DELAY)) {
      ultimoTempoClique[i] = agora;
      uint8_t numeroFaixa = i + 1; // Pino 2 -> faixa 1, Pino 3 -> faixa 2, etc.

      Serial.print("Tocando ");
      Serial.print(NOME_ESTRUTURAS[i]);
      Serial.print(" -> Faixa 0");
      Serial.println(numeroFaixa);

      // Mesmo comando do 'V01' que funcionou no teste (toca a faixa no volume 30)
      mp3.play(numeroFaixa, 30);
    }

    estadoAnterior[i] = leituraAtual;
  }

  // Continua mostrando no Monitor Serial as respostas do módulo MP3
  if (mp3.available()) {
    Serial.println(mp3.decodeMP3Answer());
  }
}
