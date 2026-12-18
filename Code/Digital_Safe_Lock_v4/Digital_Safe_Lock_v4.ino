#include <LiquidCrystal_I2C.h>
#include <Servo.h>
#include <Keypad.h>

// Setup for LCD I2C (address , number of columns , number of rows)
LiquidCrystal_I2C lcd(0x27, 16, 2);
// Servo setup
Servo lockServo;

#define RED_LED   12    // RED_LED PIN
#define GREEN_LED 13    // GREEN_LED PIN
#define SERVO_PIN 10    // Servo Pin
#define BUZZER    11    // Buzzer pin

const int LOCKED_POS = 0;    // servo angle when locked
const int OPEN_POS   = 90;   // servo angle when open
bool isOpen = false;
const int MIN_LEN      = 4;   // Minimum length for the password
const int MAX_LEN      = 8;   // Maximum length for the password
const int MAX_ATTEMPTS = 3;   // Number of allowed attempts
const int LOCKOUT_SECS = 30;  // duration of lockout , when happens
String pin = "1234";          // Current Password
String entered = "";          // Password Entered by user
int attempts = 0;             // counter of current attempts
int step = 0;                 // 0 = normal, 1 = verify old PIN, 2 = type new PIN

// Layout for the 4 x 4 keypad - 2D Array ( 4 rows , 4 columns )
char keys[4][4] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[4] = {9, 8, 7, 6};   // R1, R2, R3, R4  (arduino row pins)
byte colPins[4] = {5, 4, 3, 2};   // C1, C2, C3, C4  (arduino column pins)
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, 4, 4);  // Keypad object initialized

// Beeping function - responsible for outputing the sounds caused by buzzer.
void beep(int ms) {
  digitalWrite(BUZZER, HIGH);
  delay(ms);
  digitalWrite(BUZZER, LOW);
}

// The Show function resposible for printing the text on LCD.
void show(String line1, String line2) 
{
  lcd.clear();
  lcd.print(line1);
  lcd.setCursor(0, 1);
  lcd.print(line2);
}

// Prompt function - responsible for asking user to input the numbers depending on which state is this.
void prompt()
{
  entered = "";
  if (step == 1) // Verify Old Pin
    show("Current PIN:", "");
  else if (step == 2)  // Type New Pin
    show("New PIN:", ""); 
  else
    show("Enter Password:", ""); // Normal State
}

// Unlock function that moves the servo to 90 degrees and make green led lights up and red light down and printing the unlock message and outputing a sound for a success opening.
void unlock() 
{
  show("Access Granted!", "Press C to lock");
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);
  lockServo.write(OPEN_POS);
  isOpen = true;
  successSound();
}

// The opposite of unlock function that starts by pressing the C symbol, makes positon back to 0 degrees and lights up the red led and outputs a locksound.
void lockDoor()
{
  lockServo.write(LOCKED_POS);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);
  isOpen = false;
  show("Door Locked", "");
  lockSound()
  delay(1000);
  prompt();
}


void lockout() 
{
  step = 0;
  show("LOCKED OUT", "Wait " + String(LOCKOUT_SECS) + "s");
  lockoutSound();
  for (int s = LOCKOUT_SECS; s > 0; s--) 
  {
    show("LOCKED OUT", "Wait " + String(s) + "s");
    delay(1000);
  }
  attempts = 0;
  beep(200);                // short beep when the lockout ends
  prompt();
}
void successSound() 
{       // two quick beeps
  beep(100);
  delay(100);
  beep(100);
}

void lockoutSound() 
{       // three long beeps
  for (int i = 0; i < 3; i++) 
  {
    beep(400);
    delay(200);
  }
}

void lockSound() // short beep, then a longer one
{          
  beep(80);
  delay(80);
  beep(250);
}

void wrongPin() 
{
  attempts++;
  beep(500);
  if (attempts >= MAX_ATTEMPTS) 
  {
    lockout();
    return;
  }
  show("Wrong Password!", "Tries left: " + String(MAX_ATTEMPTS - attempts));
  delay(1500);
  step = 0;
  prompt();
}

void submit() 
{
  if (entered.length() < MIN_LEN) 
  {
    show("Too short", "Min 4 digits");
    delay(1200);
    prompt();
    return;
  }
  else if(entered.length() >= MAX_LEN)
  {
    show("Too long", "Max 8 digits");
    delay(1200);
    prompt();
    return;
  }

  if (step == 2) 
  {                 // save the new PIN
    pin = entered;
    step = 0;
    show("PIN changed!", "");
    delay(1500);
    prompt();
  }
  else if (entered == pin) // correct PIN
  {
    attempts = 0;
    if (step == 1) 
    {
      step = 2;
      prompt();
    }
    else
    {
      unlock();
    }
  }
  else 
  {
    wrongPin();
  }
}

void setup() 
{
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  lockServo.write(LOCKED_POS);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  lockServo.attach(SERVO_PIN);
  lockServo.write(0);
  digitalWrite(RED_LED, HIGH);
  prompt();
}

// 0-9 digits | # submit | * clear | A change PIN
void loop() 
{
  char key = keypad.getKey();
  if (!key) return;

  beep(50);                          // sound on every key press

  Serial.print("Key pressed: ");
  Serial.println(key);

  // While the door is open, only C does anything
  if (isOpen)
  {
    if (key == 'C') lockDoor();
    return;
  }

  if (key >= '0' && key <= '9')
  {
    if (entered.length() < MAX_LEN)
    {
      entered += key;
      lcd.setCursor(entered.length() - 1, 1);
      lcd.print('*');
    }
  }
  else if (key == '#') submit();
  else if (key == '*') prompt();
  else if (key == 'A' && step == 0 && entered.length() == 0)
  {
    step = 1;
    prompt();
  }
}