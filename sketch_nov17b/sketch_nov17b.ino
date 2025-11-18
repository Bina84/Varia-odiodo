void setup() {
  Serial.begin(9600);
  analogReference(INTERNAL); // importante!
  delay(1000);
}


void loop() {
  int raw = analogRead(A1);
  float Vf = raw * (1.1 / 1023.0);
  Serial.println(Vf, 4);  // mostra tensão com 4 casas decimais
  delay(500);
}
