#include <Arduino.h>
#include <Servo.h>
#include <FastLED.h>
#include <OneButton.h>

Servo servo;

#define SERVO_PIN 6

#define NUM_LEDS_1 300
#define NUM_LEDS_2 300
#define NUM_LEDS_3 300
#define NUM_LEDS_4 126

#define LED_PIN_1 2
#define LED_PIN_2 3
#define LED_PIN_3 4

#define BUTTONS_LED_PIN 5

#define BUTTON_PIN_1 A0
#define BUTTON_PIN_2 A1
#define BUTTON_PIN_3 A2
#define BUTTON_PIN_4 A3
#define BUTTON_PIN_5 A4
#define BUTTON_PIN_6 A5
#define BUTTON_PIN_7 A6

CRGB leds1[NUM_LEDS_1];
CRGB leds2[NUM_LEDS_2];
CRGB leds3[NUM_LEDS_3];
CRGB leds4[NUM_LEDS_4];

OneButton button1(BUTTON_PIN_1, true);
OneButton button2(BUTTON_PIN_2, true);
OneButton button3(BUTTON_PIN_3, true);
OneButton button4(BUTTON_PIN_4, true);
OneButton button5(BUTTON_PIN_5, true);
OneButton button6(BUTTON_PIN_6, true);
OneButton button7(BUTTON_PIN_7, true);

int val = 0;
int direction = true;

int selectedFloor = 0;
int prevFloor = 0;
int currentFloor = 0;

void onButtonClick1();
void onButtonClick2();
void onButtonClick3();
void onButtonClick4();
void onButtonClick5();
void onButtonClick6();
void onButtonClick7();

void animateUp();
void animateDown();
void animateButton(int floor);
void animateButtonsOff();
void animateFloor(int floor);
void animateFloorOff();

unsigned long currentTime = 0;
unsigned long prevTime = 0;

void setup()
{
  Serial.begin(115200);

  servo.attach(SERVO_PIN);
  servo.write(180);

  FastLED.addLeds<WS2812B, LED_PIN_1, GRB>(leds1, NUM_LEDS_1);
  FastLED.addLeds<WS2812B, LED_PIN_2, GRB>(leds2, NUM_LEDS_2);
  FastLED.addLeds<WS2812B, LED_PIN_3, GRB>(leds3, NUM_LEDS_3);
  FastLED.addLeds<WS2812B, BUTTONS_LED_PIN, GRB>(leds4, NUM_LEDS_4);

  FastLED.setBrightness(50);

  for (int i = 0; i < NUM_LEDS_1; i++)
  {
    leds1[i] = CRGB::Black;
  }
  FastLED.show();

  for (int i = 0; i < NUM_LEDS_2; i++)
  {
    leds2[i] = CRGB::Black;
  }
  FastLED.show();

  for (int i = 0; i < NUM_LEDS_3; i++)
  {
    leds3[i] = CRGB::Black;
  }
  FastLED.show();

  for (int i = 0; i < NUM_LEDS_4; i++)
  {
    leds4[i] = CRGB::Black;
  }
  FastLED.show();

  button1.attachClick(onButtonClick1);
  button2.attachClick(onButtonClick2);
  button3.attachClick(onButtonClick3);
  button4.attachClick(onButtonClick4);
  button5.attachClick(onButtonClick5);
  button6.attachClick(onButtonClick6);
  button7.attachClick(onButtonClick7);
}

void loop()
{
  currentTime = millis();

  button1.tick();
  button2.tick();
  button3.tick();
  button4.tick();
  button5.tick();
  button6.tick();
  button7.tick();

  if (currentTime - prevTime > 100)
  {
    if (selectedFloor != 0)
    {
      if (direction)
      {
        if (val < 180)
        {
          val += 1;
          servo.write(val);
        }
        else
        {
          direction = !direction;
        }
      }
      else
      {
        if (val > 0)
        {
          val -= 1;
          servo.write(val);
        }
        else
        {
          direction = !direction;
        }
      }

      if (val >= 0 && val < 26)
      {
        currentFloor = 1;

        if (currentFloor != prevFloor)
        {
          prevFloor = currentFloor;
          animateFloor(currentFloor);
        }
      }
      else if (val >= 26 && val < 52)
      {
        currentFloor = 2;

        if (currentFloor != prevFloor)
        {
          prevFloor = currentFloor;
          animateFloor(currentFloor);
        }
      }
      else if (val >= 52 && val < 78)
      {
        currentFloor = 3;

        if (currentFloor != prevFloor)
        {
          prevFloor = currentFloor;
          animateFloor(currentFloor);
        }
      }
      else if (val >= 78 && val < 104)
      {
        currentFloor = 4;

        if (currentFloor != prevFloor)
        {
          prevFloor = currentFloor;
          animateFloor(currentFloor);
        }
      }
      else if (val >= 104 && val < 130)
      {
        currentFloor = 5;

        if (currentFloor != prevFloor)
        {
          prevFloor = currentFloor;
          animateFloor(currentFloor);
        }
      }
      else if (val >= 130 && val < 156)
      {
        currentFloor = 6;

        if (currentFloor != prevFloor)
        {
          prevFloor = currentFloor;
          animateFloor(currentFloor);
        }
      }
      else if (val >= 156 && val < 180)
      {
        currentFloor = 7;

        if (currentFloor != prevFloor)
        {
          prevFloor = currentFloor;
          animateFloor(currentFloor);
        }
      }
    }
    prevTime = currentTime;
  }
}

// левый низ 0 - 299
// левый верх - 300 - 374
// центр 375 - 524
// правый верх 525 - 599
// правый низ - 600 - 899

void onButtonClick1()
{
  Serial.println("CLICK 1");
  if (selectedFloor != 1)
  {
    animateButton(0);
    selectedFloor = 1;
  }
  else if (selectedFloor == 1)
  {
    selectedFloor = 0;
    animateButtonsOff();
  }
}

void onButtonClick2()
{
  Serial.println("CLICK 2");

  if (selectedFloor != 2)
  {
    animateButton(1);
    selectedFloor = 2;
  }
  else if (selectedFloor == 2)
  {
    selectedFloor = 0;
    animateButtonsOff();
  }

  // while (true)
  //{
  animateDown();
  // FastLED.clear(true);
  animateUp();
  // FastLED.clear(true);
  //}
}

void onButtonClick3()
{
  Serial.println("CLICK 3");
  if (selectedFloor != 3)
  {
    animateButton(2);
    selectedFloor = 3;
  }
  else if (selectedFloor == 3)
  {
    selectedFloor = 0;
    animateButtonsOff();
  }
}

void onButtonClick4()
{
  Serial.println("CLICK 4");
  if (selectedFloor != 4)
  {
    animateButton(3);
    selectedFloor = 4;
  }
  else if (selectedFloor == 4)
  {
    selectedFloor = 0;
    animateButtonsOff();
  }
}

void onButtonClick5()
{
  Serial.println("CLICK 5");
  if (selectedFloor != 5)
  {
    animateButton(4);
    selectedFloor = 5;
  }
  else if (selectedFloor == 5)
  {
    selectedFloor = 0;
    animateButtonsOff();
  }
}

void onButtonClick6()
{
  Serial.println("CLICK 6");
  if (selectedFloor != 6)
  {
    animateButton(5);
    selectedFloor = 6;
  }
  else if (selectedFloor == 6)
  {
    selectedFloor = 0;
    animateButtonsOff();
  }
}

void onButtonClick7()
{
  Serial.println("CLICK 7");
  if (selectedFloor != 7)
  {
    animateButton(6);
    selectedFloor = 7;
  }
  else if (selectedFloor == 7)
  {
    selectedFloor = 0;
    animateButtonsOff();
  }
}

void animateUp()
{
  for (int cnt1 = 14; cnt1 > 0; cnt1--)
  {
    for (int cnt2 = 0; cnt2 < 20; cnt2++)
    {
      if (cnt2 % 2 == 0)
      {
        leds2[cnt2 * 15 + cnt1] = CRGB::White;

        if (cnt1 < 5)
        {
          leds2[cnt2 * 15 + cnt1 + 10] = CRGB::Black;
        }
      }
      else
      {
        leds2[cnt2 * 15 + 15 - cnt1] = CRGB::White;

        if (cnt1 < 5)
        {
          leds2[cnt2 * 15 + 15 - cnt1 - 10] = CRGB::Black;
        }
      }
    }
    FastLED.show();
    delay(10);
  }

  // FastLED.clear(true);

  for (int cnt1 = 0; cnt1 < 60; cnt1++)
  {
    for (int cnt2 = 0; cnt2 < 5; cnt2++)
    {
      if (cnt2 % 2 == 0)
      {
        leds1[cnt2 * 60 + cnt1] = CRGB::White;
        leds3[cnt2 * 60 + cnt1] = CRGB::White;

        if (cnt1 > 9)
        {
          leds1[cnt2 * 60 + cnt1 - 10] = CRGB::Black;
          leds3[cnt2 * 60 + cnt1 - 10] = CRGB::Black;
        }
      }
      else
      {
        leds1[cnt2 * 60 + 60 - cnt1] = CRGB::White;
        leds3[cnt2 * 60 + 60 - cnt1] = CRGB::White;

        if (cnt1 > 9)
        {
          leds1[cnt2 * 60 + 60 - cnt1 + 10] = CRGB::Black;
          leds3[cnt2 * 60 + 60 - cnt1 + 10] = CRGB::Black;
        }
      }
    }
    FastLED.show();
    delay(10);
  }
}

void animateDown()
{
  for (int cnt1 = 59; cnt1 > 0; cnt1--)
  {
    for (int cnt2 = 0; cnt2 < 5; cnt2++)
    {
      if (cnt2 % 2 == 0)
      {
        leds1[cnt2 * 60 + cnt1] = CRGB::White;
        leds3[cnt2 * 60 + cnt1] = CRGB::White;

        if (cnt1 < 50)
        {
          leds1[cnt2 * 60 + cnt1 + 10] = CRGB::Black;
          leds3[cnt2 * 60 + cnt1 + 10] = CRGB::Black;
        }
      }
      else
      {
        leds1[cnt2 * 60 + 60 - cnt1] = CRGB::White;
        leds3[cnt2 * 60 + 60 - cnt1] = CRGB::White;

        if (cnt1 < 50)
        {
          leds1[cnt2 * 60 + 60 - cnt1 - 10] = CRGB::Black;
          leds3[cnt2 * 60 + 60 - cnt1 - 10] = CRGB::Black;
        }
      }
    }
    FastLED.show();
    delay(10);
  }

  // FastLED.clear(true);

  for (int cnt1 = 0; cnt1 < 15; cnt1++)
  {
    for (int cnt2 = 0; cnt2 < 20; cnt2++)
    {
      if (cnt2 % 2 == 0)
      {
        leds2[cnt2 * 15 + cnt1] = CRGB::White;

        if (cnt1 > 9)
        {
          leds2[cnt2 * 15 + cnt1 - 10] = CRGB::Black;
        }
      }
      else
      {
        leds2[cnt2 * 15 + 15 - cnt1] = CRGB::White;

        if (cnt1 > 9)
        {
          leds2[cnt2 * 15 + 15 - cnt1 + 10] = CRGB::Black;
        }
      }
    }
    FastLED.show();
    delay(10);
  }
}

void animateButton(int floor)
{
  for (int i = 0; i < NUM_LEDS_4; i++)
  {
    leds4[i] = CRGB::Black;
  }
  FastLED.show();

  int offset = floor * 17;
  for (int i = 0; i < 17; i++)
  {
    leds4[offset + i] = CRGB::White;
  }
  FastLED.show();
}

void animateButtonsOff()
{
  for (int i = 0; i < 119; i++)
  {
    leds4[i] = CRGB::Black;
  }
  FastLED.show();
}

void animateFloor(int floor)
{
  for (int i = 118; i < 126; i++)
  {
    leds4[i] = CRGB::Black;
  }
  FastLED.show();

  int offset = 119;
  leds4[offset + floor - 1] = CRGB::White;
  FastLED.show();
}

void animateFloorOff()
{
  for (int i = 118; i < 126; i++)
  {
    leds4[i] = CRGB::Black;
  }
  FastLED.show();
}

/*
void animateUp()
{
  for (int cnt1 = 0; cnt1 < 60; cnt1++)
  {
    for (int cnt2 = 0; cnt2 < 5; cnt2++)
    {
      if (cnt2 % 2 == 0)
      {
        leds[cnt2 * 60 + cnt1] = CRGB::White;

        if (cnt1 > 9)
        {
          leds[(cnt2 * 60 + cnt1) - 10] = CRGB::Black;
        }
      }
      else
      {
        leds[cnt2 * 60 + 60 - cnt1] = CRGB::White;

        if (cnt1 > 9)
        {
          leds[(cnt2 * 60 + 60 - cnt1) + 10] = CRGB::Black;
        }
      }
    }
    FastLED.show();
    delay(10);
  }
}
*/

// левый низ 0 - 299
// левый верх - 300 - 374
// центр 375 - 524
// правый верх 525 - 599
// правй низ - 600 - 899

/*
void animateDown()
{
  for (int cnt1 = 59; cnt1 > 0; cnt1--)
  {
    for (int cnt2 = 0; cnt2 < 5; cnt2++)
    {
      if (cnt2 % 2 == 0)
      {
        leds[cnt2 * 60 + cnt1] = CRGB::White;

        if (cnt1 < 50)
        {
          leds[(cnt2 * 60 + cnt1) + 10] = CRGB::Black;
        }
      }
      else
      {
        leds[cnt2 * 60 + 60 - cnt1] = CRGB::White;

        if (cnt1 < 50)
        {
          leds[(cnt2 * 60 + 60 - cnt1) - 10] = CRGB::Black;
        }
      }
    }
    FastLED.show();
    delay(10);
  }
}
*/
