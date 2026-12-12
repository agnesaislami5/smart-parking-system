#include <Servo.h>
#include <IRremote.h>
#include <TM1637Display.h> 
#define TRIG 12
#define ECHO 13
#define PWM 9
#define RECV_PIN 8
#define TM1637_CLK 11  
#define TM1637_DIO 10 
const int ldrPins[6] = { A0, A1, A2, A3, A4, A5 };
const int ledPins[6] = { 2, 3, 4, 5, 6, 7 };

Servo myservo;
IRrecv irrecv(RECV_PIN);
TM1637Display display(TM1637_CLK, TM1637_DIO);  
uint32_t kodiIR_Button1 = 0xC;  

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(RECV_PIN, DISABLE_LED_FEEDBACK);
  for (int i = 0; i < 6; i++) {
    pinMode(ledPins[i], OUTPUT);
  }
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  myservo.attach(PWM);
  myservo.write(0);  
  display.setBrightness(7);
}

void loop() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long duration = pulseIn(ECHO, HIGH);
  float distance = duration * 0.034 / 2;
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (IrReceiver.decode()) {
    Serial.print("IR Kodi: 0x");
    Serial.println(IrReceiver.decodedIRData.decodedRawData, HEX);

    if (IrReceiver.decodedIRData.decodedRawData == kodiIR_Button1) {
      myservo.write(45);
      delay(3000);
      myservo.write(0);
      delay(500);
    }
    IrReceiver.resume();  
  }
  int Nr_Parking = 0;
  for (int i = 0; i < 6; i++) {
    int ldrValue = analogRead(ldrPins[i]);

    if (ldrValue > 125) {
      digitalWrite(ledPins[i], HIGH);
      
      Nr_Parking++;
    } else {
      digitalWrite(ledPins[i], LOW);
    }
  }

  display.showNumberDec(Nr_Parking);
  if (distance > 0 && distance < 10 && Nr_Parking != 0)   {
    myservo.write(45);
    delay(3000);
    myservo.write(0);
    delay(500);
  }
  delay(200);
}
