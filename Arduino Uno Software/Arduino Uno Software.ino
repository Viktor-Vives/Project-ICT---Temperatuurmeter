
#include <LiquidCrystal.h>
#include "Arduino_LED_Matrix.h"

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);
ArduinoLEDMatrix matrix;

const int sensorPin = A0;

// 3x5 digit patterns
const byte digits[10][5][3] = {
  {{1,1,1},{1,0,1},{1,0,1},{1,0,1},{1,1,1}}, // 0
  {{0,1,0},{1,1,0},{0,1,0},{0,1,0},{1,1,1}}, // 1
  {{1,1,1},{0,0,1},{1,1,1},{1,0,0},{1,1,1}}, // 2
  {{1,1,1},{0,0,1},{0,1,1},{0,0,1},{1,1,1}}, // 3
  {{1,0,1},{1,0,1},{1,1,1},{0,0,1},{0,0,1}}, // 4
  {{1,1,1},{1,0,0},{1,1,1},{0,0,1},{1,1,1}}, // 5
  {{1,1,1},{1,0,0},{1,1,1},{1,0,1},{1,1,1}}, // 6
  {{1,1,1},{0,0,1},{0,1,0},{0,1,0},{0,1,0}}, // 7
  {{1,1,1},{1,0,1},{1,1,1},{1,0,1},{1,1,1}}, // 8
  {{1,1,1},{1,0,1},{1,1,1},{0,0,1},{1,1,1}}  // 9
};

void setup()
{
  Serial.begin(9600);

  lcd.begin(16, 2);
  matrix.begin();

  lcd.setCursor(0, 0);
  lcd.print("Temperature:");
}

void loop()
{

  int sensorValue = analogRead(sensorPin);

  float voltage = analogRead(A0) * (5.0 / 1023.0);
  float temperature = (voltage - 0.500) * 100.0;

  // LCD display
  lcd.setCursor(0, 1);
  lcd.print(temperature, 1);
  lcd.print(" C       ");

  // LED matrix display
  int temp = (int)temperature;

  // Limit display to 0-99
  temp = constrain(temp, 0, 99);

  int tens = temp / 10;
  int units = temp % 10;

  uint8_t frame[8][12] = {0};

  // Display first digit
  for (int row = 0; row < 5; row++)
  {
    for (int col = 0; col < 3; col++)
    {
      frame[row + 1][col + 1] = digits[tens][row][col];
      frame[row + 1][col + 6] = digits[units][row][col];
    }
  }

 uint8_t rotatedFrame[8][12] = {0};

for (int row = 0; row < 8; row++)
{
    for (int col = 0; col < 12; col++)
    {
        rotatedFrame[7 - row][11 - col] = frame[row][col];
    }
}
Serial.println(temperature, 1);

matrix.renderBitmap(rotatedFrame, 8, 12);


  delay(1000);
}
