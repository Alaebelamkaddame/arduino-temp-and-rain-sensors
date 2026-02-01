#include <DHT.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

/* dok les libraries*/
#define DHTPIN 8
#define DHTTYPE DHT11
#define SERVO_PIN 3
#define SENSOR_PIN 2

/* -les objet etc... */
DHT dht(DHTPIN, DHTTYPE);
Servo myServo;
LiquidCrystal_I2C lcd(0x27, 16, 2);
int Relay_pin = 7;

/* var */
float temp = 0;
float humid = 0;

void setup() {
  Serial.begin(9600);

  dht.begin();

  pinMode(7, OUTPUT);

  lcd.init();
  lcd.backlight();
  lcd.clear();

  pinMode(SENSOR_PIN, INPUT_PULLUP);   

  myServo.attach(SERVO_PIN);
  myServo.write(0);   
}

void loop() {
  delay(2000);

  humid = dht.readHumidity();
  temp  = dht.readTemperature();
  int sensorData = digitalRead(SENSOR_PIN);

  if (isnan(temp) || isnan(humid)) {
    Serial.println("Failed to read from DHT sensor!");
    lcd.setCursor(0, 0);
    lcd.print("Sensor error   ");
    lcd.setCursor(0, 1);
    lcd.print("Check DHT      ");
    return;
  }

  /*output lighaykon f serial*/
  Serial.print("Temp: ");
  Serial.print(temp);
  Serial.print(" C | Humidity: ");
  Serial.print(humid);
  Serial.println(" %");

  /* l'ecran- */
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temp);
  lcd.print(" C   ");


  lcd.setCursor(0, 1);
  lcd.print("Humidity: ");
  lcd.print(humid);
  lcd.print(" %   ");

  /* servo etc.. */
  
  if (sensorData == LOW || temp >= 20) {
    myServo.write(90);
    digitalWrite(Relay_pin, HIGH);
    Serial.print("fan ON");

  } else {
    myServo.write(0);
    digitalWrite(Relay_pin, LOW);
    Serial.print("fan OFF");
  }


}
