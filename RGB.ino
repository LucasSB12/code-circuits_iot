/**
 *---------------------------------------------------------------
 * @file    Controle_LED_RGB.ino
 * @brief   Controle das cores de um LED RGB utilizando PWM
 * @author  Lucas Boeing
 * @date    23/11/2026
 * @version 1.0.0
 *---------------------------------------------------------------
 * @section HARDWARE - Componentes utilizados
 *
 * - Microcontrolador: Arduino Uno
 *
 * - Saídas:
 *     LED RGB - Anodo ou Catodo Comum
 *     LED Vermelho - pino 9
 *     LED Verde - pino 10
 *     LED Azul - pino 11
 *
 *---------------------------------------------------------------
 * @section DESCRIPTION
 *
 * 1. Configura os três pinos do LED RGB como saída (setup).
 *
 * 2. Inicializa o funcionamento do programa.
 *
 * 3. Altera continuamente a cor do LED RGB (loop):
 *
 *    - Acende a cor vermelha:
 *        Vermelho = 255
 *        Verde    = 0
 *        Azul     = 0
 *
 *    - Aguarda 1 segundo.
 *
 *    - Acende a cor verde:
 *        Vermelho = 0
 *        Verde    = 255
 *        Azul     = 0
 *
 *    - Aguarda 1 segundo.
 *
 *    - Acende a cor azul:
 *        Vermelho = 0
 *        Verde    = 0
 *        Azul     = 255
 *
 *    - Aguarda 1 segundo.
 *
 * 4. Repete continuamente a sequência de cores.
 *
 *---------------------------------------------------------------
 * @section FUNCTION - corRGB()
 *
 * - Recebe três parâmetros inteiros:
 *     vermelho: intensidade da cor vermelha.
 *     verde:    intensidade da cor verde.
 *     azul:     intensidade da cor azul.
 *
 * - Utiliza analogWrite() para controlar a intensidade
 *   de cada canal do LED RGB por meio de PWM.
 *
 * - Os valores de intensidade variam de 0 a 255:
 *     0   = intensidade mínima (desligado).
 *     255 = intensidade máxima.
 *
 *---------------------------------------------------------------
 * @section MAPEAMENTO LÓGICO
 *
 * - Pino 9  -> Canal vermelho.
 * - Pino 10 -> Canal verde.
 * - Pino 11 -> Canal azul.
 *
 * - analogWrite():
 *     0   = LED desligado.
 *     255 = LED com intensidade máxima.
 *
 * - delay(1000):
 *     Pausa a execução por 1000 milissegundos (1 segundo).
 *
 *---------------------------------------------------------------
 */

// C++ code

#define pinoVermelho 9
#define pinoVerde 10
#define pinoAzul 11

/**
 * @brief Configura os pinos do LED RGB como saída.
 */
void setup() {
  pinMode(pinoVermelho, OUTPUT);
  pinMode(pinoVerde, OUTPUT);
  pinMode(pinoAzul, OUTPUT);
}

/**
 * @brief Executa continuamente a sequência de cores RGB.
 *
 * Alterna entre vermelho, verde e azul, mantendo cada cor
 * acesa durante 1 segundo.
 */
void loop() {
  corRGB(255, 0, 0);
  delay(1000);

  corRGB(0, 255, 0);
  delay(1000);

  corRGB(0, 0, 255);
  delay(1000);
}

/**
 * @brief Define a intensidade de cada canal do LED RGB.
 *
 * @param vermelho Intensidade do canal vermelho (0 a 255).
 * @param verde    Intensidade do canal verde (0 a 255).
 * @param azul     Intensidade do canal azul (0 a 255).
 *
 * Utiliza PWM para controlar individualmente cada canal,
 * permitindo formar diferentes cores através da combinação
 * das intensidades RGB.
 */
void corRGB(int vermelho, int verde, int azul) {
  analogWrite(pinoVermelho, vermelho);
  analogWrite(pinoVerde, verde);
  analogWrite(pinoAzul, azul);
}
