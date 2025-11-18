// Definições de Pinos e Constantes
const int DIODE_PIN = A1; // Pino analógico conectado diretamente ao Ânodo do diodo.

// Tensão da Referência Interna do Arduino (usada para o ADC)
const float VREF_ADC = 1.1; // 1.1 Volts (Melhora a resolução para tensões baixas)

// --- Parâmetros de Calibração CRÍTICOS ---
// ESTES VALORES DEVEM SER AJUSTADOS COM MEDIÇÕES REAIS PARA O SEU DIODO.
// A precisão da temperatura depende EXCLUSIVAMENTE desta calibração.

// Tensão de Polarização Direta (Vf) medida no pino A0 quando a temperatura é T_REF.
// Começamos com um valor típico, mas você deve medir com um multímetro.
const float VF_REF = 0.6688; // Ex: Tensão medida em Volts a temperatura ambiente°C 0.6667

// Temperatura ambiente em que a medição VF_REF foi feita.
const float T_REF = 28.0; // Ex: 25.0 Graus Celsius 336 30

// Coeficiente de temperatura para diodos de silício, em V/°C.
// Varia tipicamente de -2.0 mV/°C a -2.4 mV/°C. Usaremos -2.2 mV/°C.
const float TEMP_COEFF = -0.002278; // -2.2 mV/°C convertido para -0.0022(78) V/°C
// ---------------------------------------------------


void setup() {
  Serial.begin(9600);
  
  // *** CONFIGURAÇÃO ESSENCIAL: ***
  // Define a tensão de referência do Conversor Analógico-Digital (ADC) para 1.1V (Interna).
  // Isso aumenta a resolução, pois a tensão do diodo é baixa (0.6V - 0.7V).
  analogReference(INTERNAL); 
  
  Serial.println("--- Sensor de Temperatura ---");
  //Serial.print("Referência ADC: ");
  //Serial.print(VREF_ADC, 2);
  //Serial.println(" V");
  Serial.println("---------------------------------------------");
}


void loop() {
  // 1. Leitura do Sinal Analógico (Valor de 0 a 1023)
  int analogValue = analogRead(DIODE_PIN);

  // 2. Conversão da Leitura Analógica para Tensão Real (Vf)
  // V_f = valor_lido * (Tensão de Referência / 1024)
  // Usamos 1023.0 para precisão em ponto flutuante.
  float V_f = analogValue * (VREF_ADC / 1023.0);
  
  // 3. Cálculo da Temperatura em Graus Celsius
  // A variação de tensão em relação ao ponto de referência é: (V_f - VF_REF)
  // A temperatura é calculada usando a taxa de variação (TEMP_COEFF):
  // T = T_REF + (Variação de Tensão / Coeficiente)
  float temperatureC = T_REF + ( (V_f - VF_REF) / TEMP_COEFF );

  // Exibir os resultados
  //Serial.print("Leitura ADC: ");
  //Serial.println(analogValue);
  //Serial.print("Tensão Diodo (Vf): ");
  Serial.print(V_f, 4); // 4 casas decimais
  Serial.println(" V");
  Serial.print("Temperatura: ");
  Serial.print(temperatureC, 2); // 2 casas decimais
  Serial.println(" °C");
  Serial.println("---------------------------------------------");

  delay(3500); // Aguarda 2 segundos antes da próxima leitura
}
