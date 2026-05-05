const int pins[5]   = {2,3,4,5,6};
const int values[5] = {10,20,30,40,50};
const int button = 7;   // reset button

int lastState[5] = {HIGH,HIGH,HIGH,HIGH,HIGH};
int buttonstate = HIGH;

int touchCount = 0;
int total = 0;
bool locked = false;   // stops touches after 3

//------------------------------------------------

void setup()
{
  Serial.begin(9600);
  for(int i=0;i<5;i++)
  pinMode(pins[i], INPUT_PULLUP);

  pinMode(button, INPUT_PULLUP);

  Serial.println("Get  Ready");
}

//------------------------------------------------

void loop()
{
  // -------- RESET BUTTON --------
  int resetState = digitalRead(button);

  if(buttonstate == HIGH && resetState == LOW)
  {
    Serial.println("reset successfully");

    touchCount = 0;
    total = 0;
    locked = false;
  }

  buttonstate = resetState;

  // -------- TOUCH LOGIC --------
  if(!locked)   // work only if not locked
  {
    for(int i=0;i<5;i++)
    {
      int currentState = digitalRead(pins[i]);

      // NEW TOUCH DETECT
      if(lastState[i] == HIGH && currentState == LOW)
      {
        touchCount++;
        total += values[i];

        Serial.print("Touch ");
        Serial.print(touchCount);
        Serial.print(" -> Sum = ");
        Serial.println(total);

        // AFTER 3 TOUCHES LOCK SYSTEM
        if(touchCount == 3)
        {
          Serial.println("press the button to reset");
          locked = true;
        }
      }

      lastState[i] = currentState;
    }
  }

  delay(10);
}