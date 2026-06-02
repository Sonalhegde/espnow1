#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <ESP32Servo.h>
#include <NewPing.h>

#include <WiFi.h>
#include <esp_now.h>

// ================= OLED =================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

#define SDA_PIN 21
#define SCL_PIN 22

Adafruit_SH1106G display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

// ================= PINS =================

#define IR_PIN 35
#define MOISTURE_PIN 34

#define TRIG_PIN 5
#define ECHO_PIN 18

#define SERVO_PIN 19

#define LED_R 25
#define LED_G 26
#define LED_B 27

#define MAX_DISTANCE 400

// ================= SENSOR VALUES =================

const int dryValue = 4095;
const int wetValue = 1500;

// ================= OBJECTS =================

NewPing sonar(
  TRIG_PIN,
  ECHO_PIN,
  MAX_DISTANCE
);

Servo myservo;

// ================= VARIABLES =================

int distance = 0;
int pos = 90;

unsigned long previousMillis = 0;
const unsigned long interval = 500;

// ================= ESP NOW =================

typedef struct {

  char device[20];
  char status[40];
  int value;

} Message;

Message incomingMessage;

bool showRFIDMessage = false;

unsigned long rfidStartTime = 0;

String rfidText = "";

// ================= OLED FUNCTION =================

void updateOLED(
  String line1,
  String line2,
  String line3)
{
  display.clearDisplay();

  display.setCursor(0, 0);
  display.println(line1);

  display.setCursor(0, 20);
  display.println(line2);

  display.setCursor(0, 40);
  display.println(line3);

  display.display();
}

// ================= RECEIVE CALLBACK =================

void onReceive(
  const esp_now_recv_info_t *info,
  const uint8_t *data,
  int len)
{
  memcpy(
    &incomingMessage,
    data,
    sizeof(incomingMessage)
  );

  Serial.println("Message Received");

  Serial.print("Device: ");
  Serial.println(incomingMessage.device);

  Serial.print("Status: ");
  Serial.println(incomingMessage.status);

  if (
    strcmp(
      incomingMessage.device,
      "RFID"
    ) == 0
  )
  {
    rfidText =
      incomingMessage.status;

    showRFIDMessage = true;

    rfidStartTime = millis();
  }
}

// ================= DISTANCE =================

int getDistance()
{
  delay(50);

  return sonar.ping_cm();
}
// ================= DRY BIN =================

void dry_bin_Lid()
{
  for (pos = 90; pos >= 0; pos -= 5)
  {
    myservo.write(pos);
    delay(15);
  }

  delay(1000);

  for (pos = 0; pos <= 90; pos += 5)
  {
    myservo.write(pos);
    delay(15);
  }
}

// ================= WET BIN =================

void wet_bin_Lid()
{
  for (pos = 90; pos <= 180; pos += 5)
  {
    myservo.write(pos);
    delay(15);
  }

  delay(1000);

  for (pos = 180; pos >= 90; pos -= 5)
  {
    myservo.write(pos);
    delay(15);
  }
}

// ================= BIN FULL =================

void bin_Full()
{
  unsigned long currentMillis =
      millis();

  if (
      currentMillis -
          previousMillis >=
      interval)
  {
    previousMillis =
        currentMillis;

    digitalWrite(
        LED_R,
        !digitalRead(LED_R));
  }
}

// ================= SETUP =================

void setup()
{
  Serial.begin(115200);

  pinMode(IR_PIN, INPUT);
  pinMode(MOISTURE_PIN, INPUT);

  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);

  digitalWrite(LED_R, LOW);
  digitalWrite(LED_G, LOW);
  digitalWrite(LED_B, LOW);

  myservo.attach(SERVO_PIN);
  myservo.write(90);

  Wire.begin(
      SDA_PIN,
      SCL_PIN);

  if (!display.begin(0x3C))
  {
    Serial.println(
        "OLED FAILED");

    while (true)
      ;
  }

  display.clearDisplay();
  display.display();

  display.setTextSize(1);
  display.setTextColor(
      SH110X_WHITE);

  WiFi.mode(WIFI_STA);

  Serial.print(
      "Receiver MAC: ");

  Serial.println(
      WiFi.macAddress());

  if (esp_now_init() != ESP_OK)
  {
    Serial.println(
        "ESP NOW FAILED");

    while (true)
      ;
  }

  esp_now_register_recv_cb(
      onReceive);

  updateOLED(
      "SMART BIN",
      "ESP NOW READY",
      "");
}

// ================= LOOP =================

void loop()
{
  // RFID MESSAGE SCREEN

  if (showRFIDMessage)
  {
    updateOLED(
        "RFID SYSTEM",
        rfidText,
        "");

    if (
        millis() -
            rfidStartTime >
        5000)
    {
      showRFIDMessage =
          false;
    }

    return;
  }

  // NORMAL BIN LOGIC

  int irState =
      digitalRead(IR_PIN);

  int rawValue =
      analogRead(
          MOISTURE_PIN);

  distance =
      getDistance();

  int percentage =
      map(
          rawValue,
          dryValue,
          wetValue,
          0,
          100);

  percentage =
      constrain(
          percentage,
          0,
          100);

  // BIN FULL

  if (
      distance > 0 &&
      distance <= 10)
  {
    updateOLED(
        "BIN FULL !!",
        "PLEASE CLEAR",
        "");

    bin_Full();
  }

  // OBJECT DETECTED

  else if (irState == LOW)
  {
    digitalWrite(
        LED_R,
        LOW);

    if (rawValue < 3000)
    {
      digitalWrite(
          LED_B,
          HIGH);

      updateOLED(
          "WET WASTE",
          "LID OPENING",
          "");

      wet_bin_Lid();

      digitalWrite(
          LED_B,
          LOW);
    }
    else
    {
      digitalWrite(
          LED_G,
          HIGH);

      updateOLED(
          "DRY WASTE",
          "LID OPENING",
          "");

      dry_bin_Lid();

      digitalWrite(
          LED_G,
          LOW);
    }
  }

  else
  {
    digitalWrite(
        LED_R,
        LOW);

    updateOLED(
        "Moist: " +
            String(
                percentage) +
            "%",
        "Dist: " +
            String(
                distance) +
            " cm",
        "Waiting...");
  }

  delay(500);
}-----------------------------------#