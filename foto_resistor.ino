
/**
 *---------------------------------------------------------------
 * @file    Sensor_LDR.ino
 * @brief   Acionamento de um LED vermelho de acordo com a
 *          intensidade luminosa detectada por um sensor LDR.
 * @author  Lucas Boeing
 * @date    23/11/2026
 * @version 1.0.0
 *---------------------------------------------------------------
 * @section HARDWARE - Componentes utilizados
 *
 * - Microcontrolador: Arduino Uno
 *
 * - Entradas:
 *     Sensor LDR - pino analógico A1.
 *
 * - Saídas:
 *     LED Vermelho - pino digital 8.
 *
 * - Comunicação:
 *     Monitor Serial - 9600 baud.
 *
 *---------------------------------------------------------------
 * @section DESCRIPTION
 *
 * 1. Configura o pino do LED vermelho como saída (setup).
 *
 * 2. Inicializa a comunicação serial com velocidade de
 *    9600 bits por segundo.
 *
 * 3. Realiza continuamente a leitura do sensor LDR (loop),
 *    utilizando analogRead().
 *
 * 4. Armazena o valor lido pelo sensor na variável valorLDR.
 *
 * 5. Envia o valor da leitura do LDR para o Monitor Serial,
 *    utilizando Serial.println().
 *
 * 6. Verifica a intensidade luminosa detectada pelo sensor:
 *
 *    - Quando o valor do LDR for menor que 400:
 *        Acende o LED vermelho.
 *
 *    - Quando o valor do LDR for maior ou igual a 400:
 *        Apaga o LED vermelho.
 *
 * 7. Repete continuamente o processo de leitura e
 *    acionamento do LED.
 *
 *---------------------------------------------------------------
 * @section FUNCTION - Leitura do sensor LDR
 *
 * - Utiliza analogRead() para realizar a leitura analógica
 *   do sensor conectado ao pino A1.
 *
 * - A leitura do Arduino Uno varia de 0 a 1023:
 *     0    = menor valor de leitura.
 *     1023 = maior valor de leitura.
 *
 * - O valor 400 é utilizado como limite para determinar
 *   o acionamento do LED.
 *
 *---------------------------------------------------------------
 * @section MAPEAMENTO LÓGICO
 *
 * - Sensor LDR:
 *     Pino A1.
 *
 * - LED Vermelho:
 *     Pino 8.
 *
 * - Condição de acionamento:
 *     valorLDR < 400  -> LED ligado (HIGH).
 *     valorLDR >= 400 -> LED desligado (LOW).
 *
 * - Comunicação Serial:
 *     Velocidade de 9600 baud.
 *
 *---------------------------------------------------------------
 */

// C++ code

#define pinoLDR A1
#define LEDVERMELHO 8

/**
 * @brief Configura o LED e inicializa a comunicação serial.
 */
void setup()
{
  pinMode(LEDVERMELHO, OUTPUT);

  Serial.begin(9600);
}

/**
 * @brief Realiza a leitura do sensor LDR e controla o LED.
 *
 * Lê continuamente a intensidade luminosa detectada pelo
 * sensor e compara o resultado com o limite de 400.
 *
 * Caso a leitura seja inferior a 400, o LED vermelho é
 * aceso. Caso contrário, permanece apagado.
 */
void loop()
{
  int valorLDR = analogRead(pinoLDR);

  Serial.println(valorLDR);

  if(valorLDR < 400)
  {
    digitalWrite(LEDVERMELHO, HIGH);
  }
  else
  {
    digitalWrite(LEDVERMELHO, LOW);
  }
}
