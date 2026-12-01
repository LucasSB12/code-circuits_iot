
/**
 *---------------------------------------------------------------
 * @file    Sensor_DHT22.ino
 * @brief   Leitura da umidade do ar, temperatura e luminosidade
 *          utilizando os sensores DHT22 e LDR.
 * @author  Lucas Boeing
 * @date    25/11/2026
 * @version 1.0.0
 *---------------------------------------------------------------
 * @section HARDWARE - Componentes utilizados
 *
 * - Microcontrolador: Arduino Uno.
 *
 * - Sensores:
 *     DHT22 - pino A1.
 *     LDR - pino A0.
 *
 * - Saídas:
 *     LED verde - pino 8.
 *     LED vermelho - pino 7.
 *     LED amarelo - pino 9.
 *     Buzzer - pino 4.
 *
 * - Comunicação:
 *     Monitor Serial - 9600 baud.
 *
 *---------------------------------------------------------------
 * @section DESCRIPTION
 *
 * 1. Inicializa a comunicação serial e os sensores.
 *
 * 2. Configura os LEDs e o buzzer como saídas.
 *
 * 3. Aguarda 2 segundos entre cada leitura.
 *
 * 4. Realiza a leitura da luminosidade pelo sensor LDR.
 *
 * 5. Realiza a leitura da umidade e temperatura pelo DHT22.
 *
 * 6. Verifica se ocorreu algum erro na leitura do DHT22.
 *
 * 7. Analisa os valores recebidos e define o nível de segurança:
 *
 *    - Verde: condições consideradas seguras.
 *    - Amarelo: condições de atenção.
 *    - Vermelho: condições de perigo, com acionamento do buzzer.
 *
 * 8. Exibe os valores dos sensores no Monitor Serial.
 *
 * 9. Repete continuamente o processo.
 *
 *---------------------------------------------------------------
 * @section MAPEAMENTO LÓGICO
 *
 * - DHT22: realiza a leitura da temperatura e umidade.
 * - LDR: identifica a intensidade da luminosidade.
 * - LED verde: indica condição segura.
 * - LED amarelo: indica condição de atenção.
 * - LED vermelho: indica condição de perigo.
 * - Buzzer: emite um sinal sonoro em situação de perigo.
 *
 *---------------------------------------------------------------
 */

// Biblioteca utilizada para controlar o sensor DHT
#include <DHT.h>

// Define o pino onde o sensor DHT22 está conectado
#define DHTPIN A1

// Define o modelo do sensor utilizado
#define DHTTYPE DHT22

// Cria o objeto responsável pelo controle do sensor DHT22
DHT dht(DHTPIN, DHTTYPE);

// Define os pinos dos componentes
#define LEDVERDE 8
#define LEDVERMELHO 7
#define BUZZER 4
#define LEDAMARELO 9
#define pinoLDR A0

/**
 * @brief Inicializa a comunicação serial e os sensores.
 */
void setup() {

  // Inicia a comunicação serial com velocidade de 9600 baud
  Serial.begin(9600);

  // Inicializa o sensor DHT22
  dht.begin();

  // Configura os LEDs e o buzzer como saídas
  pinMode(LEDVERDE, OUTPUT);
  pinMode(LEDVERMELHO, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(LEDAMARELO, OUTPUT);
}

/**
 * @brief Realiza a leitura dos sensores e controla os componentes.
 *
 * Lê os valores de temperatura, umidade e luminosidade.
 *
 * Analisa as condições recebidas para determinar o nível
 * de segurança, acionando os LEDs e o buzzer conforme necessário.
 *
 * Também apresenta os valores dos sensores no Monitor Serial.
 */
void loop() {

  // Aguarda 2 segundos antes de realizar uma nova leitura
  delay(2000);

  // Realiza a leitura da luminosidade pelo sensor LDR
  int valorLDR = analogRead(pinoLDR);

  // Realiza a leitura da umidade do ar pelo sensor DHT22
  float umidade = dht.readHumidity();

  // Realiza a leitura da temperatura em graus Celsius
  float temperatura = dht.readTemperature();

  // Verifica se ocorreu algum erro na leitura do sensor DHT22
  if (isnan(umidade) || isnan(temperatura)) {

    // Exibe uma mensagem de erro no Monitor Serial
    Serial.println("Falha ao ler o sensor DHT!");

    // Interrompe a execução atual do loop
    return;
  }

  // Verifica se a temperatura, umidade e luminosidade
  // estão dentro das condições definidas como seguras
  if (temperatura <= 26 && umidade == 40 && valorLDR > 500)
  {
    // Liga o LED verde
    digitalWrite(LEDVERDE, HIGH);

    // Desliga o LED vermelho
    digitalWrite(LEDVERMELHO, LOW);

    // Desliga o LED amarelo
    digitalWrite(LEDAMARELO, LOW);

    // Exibe a mensagem de condição segura
    Serial.println("Seguro!!");
  }

  // Verifica se existe alguma condição que indique atenção,
  // considerando temperatura, luminosidade ou umidade
  else if ((temperatura >= 26 && temperatura <= 30) ||
           (valorLDR >= 300 && valorLDR <= 500) ||
           (umidade > 60 && umidade <= 80))
  {
    // Desliga o LED verde
    digitalWrite(LEDVERDE, LOW);

    // Liga o LED amarelo
    digitalWrite(LEDAMARELO, HIGH);

    // Desliga o LED vermelho
    digitalWrite(LEDVERMELHO, LOW);
  }

  // Verifica se alguma condição indica situação de perigo
  else if ((temperatura > 30) ||
           (temperatura > 27 && valorLDR < 300) ||
           (umidade > 80))
  {
    // Desliga o LED verde
    digitalWrite(LEDVERDE, LOW);

    // Desliga o LED amarelo
    digitalWrite(LEDAMARELO, LOW);

    // Liga o LED vermelho
    digitalWrite(LEDVERMELHO, HIGH);

    // Aciona o buzzer com frequência de 1500 Hz
    // durante 500 milissegundos
    tone(BUZZER, 1500, 500);
  }

  // Exibe a umidade do ar no Monitor Serial
  Serial.print("Umidade: ");
  Serial.print(umidade);

  // Exibe a temperatura em graus Celsius
  Serial.print("% | Temperatura: ");
  Serial.print(temperatura);

  // Exibe a luminosidade identificada pelo sensor LDR
  Serial.print("°C | Luminosidade: ");
  Serial.println(valorLDR);
}
