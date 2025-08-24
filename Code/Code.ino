#include <Arduino.h>
#define LED1   26
//#define Relay1 35
#define LDR1   32
#define IR1    33
void setup() {
  // put your setup code here, to run once:
  pinMode(LED1, OUTPUT);
  //pinMode(Relay1, OUTPUT);
  pinMode(LDR1, INPUT);
  pinMode(IR1, INPUT);
  Serial.begin(115200);
}

void loop() {
  // put your main code here, to run repeatedly:
  // Check for LDR status
  int LDR1State = digitalRead(LDR1);
  // Check for IR status
  int IR1State = digitalRead(IR1);

  if(LDR1State == HIGH)
  {
    // LDR says its not Dark. LDR = HIGH -> Dark
    Serial.printf("Its Dark \n");

    if(IR1State == HIGH)
    {
      // IR = HIGH -> Person Not Present
      Serial.printf("Person Not Present \n");
    }else
    {
      // IR = HIGH -> Person Present
      Serial.printf("Person Present \n");

      // Turn ON Street Light
      digitalWrite(LED1, HIGH);
      // Wait for 1 sec
      delay(1000);
      
      // Check if Street light is ON 
      LDR1State = digitalRead(LDR1);   
      if(LDR1State == HIGH)
      {
        // LDR 1 = HIGH -> Its Dark Issue with Light 
        printf("There is a fault in Street Light \n");
      } 
      
      // Wait for 9 Sec
      delay(9000);

      // Turn OFF Light
      digitalWrite(LED1, LOW);
    }

  }else
  {
    // Its not Dark. DayLight time.
    Serial.printf("Its Not Dark \n");
  }
  
  delay(500);
}
