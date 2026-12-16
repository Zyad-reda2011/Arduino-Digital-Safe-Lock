#include <Keypad.h> 
#include <LiquidCrystal.h>
#include <Servo.h>
Servo servo;                                    //Servo
int greenLed = 5;                               //Green led
int redLed = 6;                                 //Red led
int buzzer = 4;                                 //Buzzer

LiquidCrystal lcd(12, 11, 10, 9, 8, 7);         //LCD

const byte rows = 4;    //rows
const byte columns = 4; //columns
char correctPassword[4] = {'1', '3', '7', '9'}; //Correct password
char enteredPassword[4];                        //Entered password on keypad
char charKey;                                   //Key on keypad 
int i = 0;                                      //Counter
char keypad[4][4] =                             //Keypad array
{ 
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rowsPins[4] = {A0, A1, A2, A3};           //Rows pins 
byte columnspPins[4] = {A4, A5, 3, 2};         //Columns pins 

Keypad kpad = Keypad(makeKeymap(keypad), 
rowsPins, columnspPins, 4, 4);                 //Keypad map

void setup() 
{
  servo.attach(13);
  pinMode(greenLed, OUTPUT);  
  pinMode(buzzer, OUTPUT);
  pinMode(redLed, OUTPUT);
 
  lcd.setCursor(0, 0); 
  lcd.print("Keypad Door Lock"); 
  delay(2000);
  lcd.clear();  
  lcd.setCursor(0, 0); 
  lcd.print("Password: ");    
  Serial.begin(9600);    
  Serial.println("Keypad Door Lock");  
}

void loop() 
{
  servo.write(0);
  digitalWrite(redLed,LOW);
  digitalWrite(greenLed,LOW);
  charKey = kpad.getKey();  

  if(charKey)  
  {
    enteredPassword[i++] = charKey;  

    lcd.setCursor(i, 1); 
    lcd.print("*");   
    digitalWrite(buzzer,HIGH);
    delay(100);
    digitalWrite(buzzer,LOW);
  }

  if (i == 4)
  { 
    delay(200);
    char correctPassword[4] = {'1', '3', '7', '9'};        //Correct password
 
    if ((strncmp(enteredPassword, correctPassword, 4) == 0))
    {
      lcd.clear();
      lcd.setCursor(0, 0);
      servo.write(90);
      lcd.print("Access Granted!!!"); 
      digitalWrite(greenLed, HIGH);
      digitalWrite(redLed, LOW);
      digitalWrite(buzzer, HIGH);
      delay(100);
      digitalWrite(buzzer, LOW);
      delay(100);
      digitalWrite(buzzer, HIGH);
      delay(100);
      digitalWrite(buzzer, LOW);
      delay(1000);
      lcd.clear();
      lcd.setCursor(0, 0); 
      lcd.print("Password: ");   
      i = 0;
    }

    else
    {
      lcd.clear();
      lcd.setCursor(0, 0); 
      lcd.print("Access Denied!!!");  
      digitalWrite(greenLed, LOW);
      digitalWrite(redLed, HIGH);
      digitalWrite(buzzer, HIGH);
      delay(1000);
      digitalWrite(buzzer, LOW);
      delay(1000);
      lcd.clear();
      lcd.setCursor(0, 0); 
      lcd.print("Password: "); 
      i = 0;
    }
  }
}
