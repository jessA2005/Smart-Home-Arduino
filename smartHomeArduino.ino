#include <DHT_U.h>

#include <Servo.h>

#include <LiquidCrystal.h>

#include <Key.h>
#include <Keypad.h>

Servo myServo;
DHT dht(A5, DHT11);
LiquidCrystal lcd (A0, A1, A2, A3, A4, 13);

const byte rows = 4;
const byte cols = 3;
char keys[rows][cols] = { 
  {'1', '2', '3'},
  {'4', '5', '6'},
  {'7', '8', '9'},
  {'*', '0', '#'}
};

byte rowPin[rows] = {2, 3, 4, 5};
byte colPin[cols] = {7, 8, 12};
Keypad myKeypad = Keypad(makeKeymap(keys), rowPin, colPin, rows, cols);

int counterA, counterB, counterLock;
int light;
char pass[6];
char correct[] = "123456";


void setup() {

  // put your setup code here, to run once:
  dht.begin();
  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("enter password");
  lcd.setCursor(0, 1);
  lcd.blink();
  pinMode(10, OUTPUT); //buzzer
pinMode(9, OUTPUT);
  myServo.attach(11);
  myServo.write(0);
  pinMode(A5, INPUT);
  // pinMode




}

void loop() {
if (counterLock ==3) {
lcd.print("can't enter");
lcd.setCursor(0, 1);
lcd.print("anymore");
delay(1000);
lcd.clear();

tone(10, 1000);
    delay(500);
    noTone(10);
    delay(500);
}

else {
//   // put your main code here, to run repeatedly:
char key = myKeypad.getKey();

if (key && key!= '#') {
  
  lcd.print("*");
  pass[counterA] = key;
  counterA++;
} else if (key == '#') {
  if(counterA == 6) {
    for (int i=0; i<6; i++) {
if (pass[i] == correct[i])
counterB++;
    }
    if (counterB == 6) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("CORRECT PASS");
      delay(500);
      lcd.clear();
      lcd.print("door opens");
      myServo.write(90);
      digitalWrite(9, 1);
      delay(1000);
      lcd.clear();
      delay(1000);
      myServo.write(0);
      digitalWrite(9, 0);
      while(1) {
        
      lcd.clear();
      lcd.print("Temp: ");
      lcd.print(dht.readTemperature());
      delay(500);
      lcd.setCursor(0, 1);
      lcd.print("Humidity: ");
      lcd.print(dht.readHumidity());
      delay(500);
      }




      lcd.clear();
    } else {
      lcd.clear();
      lcd.print("WRONG");
      delay(2000);
      lcd.clear();
    }
  } else {
    //wrong
    lcd.clear();
    lcd.print("WRONG");
    delay(2000);
    lcd.clear();
    counterLock++;
  }
  if (counterLock == 3) {
    lcd.clear();
    lcd.print("THIEF ALARM!!");
    tone(10, 1000);
    delay(500);
    noTone(10);
    delay(2000);
    lcd.clear();
  }

  counterA = 0;
  counterB = 0;
}
}

}
