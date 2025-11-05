// Arduino MIDI-баян: чтение 48 клавиш через 3 мультиплексора 74HC4067
// Адресные линии S0..S3 подключены к D2..D5
// Сигналы мультиплексоров подключены к A0, A1, A2

const int S0 = 2;
const int S1 = 3;
const int S2 = 4;
const int S3 = 5;

const int analogPins[3] = {A0, A1, A2}; // MUX1, MUX2, MUX3
const int numMUXes = 3;
const int channelsPerMUX = 16;

int keyThreshold = 100; // Порог для срабатывания клавиши (подбирается экспериментально)

void setup() {
  Serial.begin(115200);
  
  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);

  // Установим адреса в LOW по умолчанию
  digitalWrite(S0, LOW);
  digitalWrite(S1, LOW);
  digitalWrite(S2, LOW);
  digitalWrite(S3, LOW);
}

void loop() {
  // Для каждого мультиплексора
  for (int mux = 0; mux < numMUXes; mux++) {
    for (int channel = 0; channel < channelsPerMUX; channel++) {
      // Установим адрес мультиплексора
      setMUXAddress(channel);
      
      // Считаем аналоговое значение
      int value = analogRead(analogPins[mux]);
      
      // Проверим, нажата ли клавиша
      bool pressed = (value > keyThreshold);

      // Отправим в Serial
      Serial.print("MUX");
      Serial.print(mux+1);
      Serial.print(" Ch");
      Serial.print(channel);
      Serial.print(": ");
      Serial.println(pressed ? "ON" : "OFF");
      
      delay(1); // короткая пауза для стабилизации сигнала
    }
  }
}

// Функция выставления адреса мультиплексора на линиях S0..S3
void setMUXAddress(int channel) {
  digitalWrite(S0, channel & 0x01);
  digitalWrite(S1, (channel >> 1) & 0x01);
  digitalWrite(S2, (channel >> 2) & 0x01);
  digitalWrite(S3, (channel >> 3) & 0x01);
}
