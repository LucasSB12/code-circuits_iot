/**
 *---------------------------------------------------------------
 * @file    Sensor_Ultrassonico.ino
 * @brief   Detecta objetos utilizando o sensor ultrassônico
 *          HC-SR04 e realiza a medição da distância em centímetros.
 * @author  Lucas Boeing
 * @date    02/12/2026
 * @version 1.0.0
 *---------------------------------------------------------------
 * @section HARDWARE - Componentes utilizados
 *
 * - Microcontrolador: Arduino Uno.
 *
 * - Sensor ultrassônico HC-SR04:
 *   TRIG: Pino 12 (envia o sinal ultrassônico).
 *   ECHO: Pino 13 (recebe o sinal de retorno).
 *
 * - LED Verde: Pino 8.
 *
 * @section FUNCIONAMENTO
 *
 * O sensor HC-SR04 envia ondas ultrassônicas e recebe o
 * sinal refletido por um objeto.
 *
 * O Arduino calcula o tempo de retorno do sinal e utiliza
 * esse valor para descobrir a distância do objeto em centímetros.
 *
 * O resultado da medição é apresentado no Monitor Serial.
 *
 *---------------------------------------------------------------
 */

// Define os pinos do sensor ultrassônico
#define TRIG 12
#define ECHO 13

// Define o pino do LED verde
#define LEDVERDE 8

// Variáveis utilizadas na medição
long tempo;
float distanciaAtual;


// Função responsável por calcular a distância do objeto
void calcularDistancia() {

  // Mede o tempo que o sinal leva para retornar
  float tempo = pulseIn(ECHO, HIGH);

  // Converte o tempo em distância (centímetros)
  // O valor 0.034 representa a velocidade do som
  // e a divisão por 2 considera a ida e a volta do sinal
  float resultado = (tempo * 0.034) / 2;

  // Mostra a distância encontrada no Monitor Serial
  Serial.print("Distância: ");
  Serial.print(resultado);
  Serial.println(" cm");
}


// Configurações iniciais do Arduino
void setup() {

  // Configura o TRIG como saída
  pinMode(TRIG, OUTPUT);

  // Configura o ECHO como entrada
  pinMode(ECHO, INPUT);

  // Configura o LED verde como saída
  pinMode(LEDVERDE, OUTPUT);

  // Inicia a comunicação serial na velocidade de 9600
  Serial.begin(9600);
}


// Função principal, executada repetidamente
void loop() {

  // Mantém o TRIG desligado antes de iniciar a medição
  digitalWrite(TRIG, LOW);
  delay(300);

  // Envia um pulso para ativar o sensor ultrassônico
  digitalWrite(TRIG, HIGH);
  delay(1000);

  // Finaliza o envio do sinal
  digitalWrite(TRIG, LOW);

  // Chama a função que calcula e apresenta a distância
  calcularDistancia();
}