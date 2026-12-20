#include <DHT.h>
#include <DHT_U.h>

#include <DHT.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2);  // GANTI 0x3F Ke 0x27 kalau LCD ga muncul
DHT dht(2, DHT22); //Pin, Jenis DHT

int KIPAS = 3;    // untuk pengganti VCC/5vOLT
 
void setup(){
  lcd.init();
  // Print a message to the LCD.
  lcd.backlight(); 
  // jadikan pin power sebagai output
  pinMode(KIPAS, OUTPUT);
  // default bernilai LOW
  digitalWrite(KIPAS, LOW);
 Serial.begin(9600);
 dht.begin();
}
 
void loop(){
  
 float kelembaban = dht.readHumidity();
 float suhu = dht.readTemperature();

 Serial.print("kelembaban: ");
 Serial.print(kelembaban);
 Serial.print(" % ");
 Serial.print(" ");
 Serial.print("suhu: ");
 Serial.print(suhu);
 Serial.println(" °C ");
 
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Lembab: ");
  lcd.setCursor(7,0);
  lcd.print(kelembaban);
  lcd.print("%");

  lcd.setCursor(0,1);
  lcd.print("Suhu: ");
  lcd.setCursor(5,1);
  lcd.print(suhu);
  lcd.print((char)223);
  lcd.print("C");
  delay(800);
  
 if (suhu > 28.40) {
    digitalWrite(KIPAS, HIGH);
    Serial.println("Kipas AKTIF");
  } else {
    digitalWrite(KIPAS, LOW);
    Serial.println("Kipas MATI");
  }

  delay(500);
}
