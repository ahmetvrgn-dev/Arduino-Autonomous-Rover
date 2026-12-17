#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <LiquidCrystal_I2C.h>

Adafruit_SH1106G display(128, 64, &Wire);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// HC-SR04
#define TRIG_PIN 12
#define ECHO_PIN 13

// L298N
#define ENA 5
#define ENB 6

#define IN1 8
#define IN2 9

#define IN3 10
#define IN4 11

unsigned long lastBlink = 0;
unsigned long lastMove = 0;

int pupilX = 0;
int pupilY = 0;

int engelSayaci = 0;

const int SOL_PWM = 160;
const int SAG_PWM = 180;

float mesafeOku()
{
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  long sure = pulseIn(ECHO_PIN, HIGH);

  return sure * 0.034 / 2.0;
}

void ileri()
{
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, SOL_PWM);
  analogWrite(ENB, SAG_PWM);
}

void geri()
{
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, SOL_PWM);
  analogWrite(ENB, SAG_PWM);
}

void sagaDon()
{
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, SOL_PWM);
  analogWrite(ENB, SAG_PWM);
}

void solaDon()
{
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, SOL_PWM);
  analogWrite(ENB, SAG_PWM);
}

void dur()
{
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void gozKirp()
{
  display.clearDisplay();

  display.fillRoundRect(10,25,42,4,3,SH110X_WHITE);
  display.fillRoundRect(76,25,42,4,3,SH110X_WHITE);

  display.display();

  delay(120);
}

void normalGoz(int x,int y,int size)
{
  display.clearDisplay();

  display.fillRoundRect(10,12,42,28,10,SH110X_WHITE);
  display.fillRoundRect(76,12,42,28,10,SH110X_WHITE);

  display.fillCircle(31+x,26+y,size,SH110X_BLACK);
  display.fillCircle(97+x,26+y,size,SH110X_BLACK);

  display.display();
}

void sasirmaGoz()
{
  display.clearDisplay();

  display.drawCircle(31,26,14,SH110X_WHITE);
  display.drawCircle(97,26,14,SH110X_WHITE);

  display.fillCircle(31,26,3,SH110X_WHITE);
  display.fillCircle(97,26,3,SH110X_WHITE);

  display.display();
}

void setup()
{
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  randomSeed(analogRead(A0));

  display.begin(0x3C, true);

  lcd.init();
  lcd.backlight();

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("ROBOT AKTIF");

  lcd.setCursor(0,1);
  lcd.print("TEST MODU");

  delay(2000);
}

void loop()
{
  float mesafe = mesafeOku();

  if (millis() - lastBlink > 5000)
  {
    gozKirp();
    lastBlink = millis();
  }

  if (millis() - lastMove > 800)
  {
    pupilX = random(-5, 6);
    pupilY = random(-3, 4);

    lastMove = millis();
  }

  // Göz animasyonu

  if (mesafe > 35)
  {
    normalGoz(pupilX, pupilY, 6);
  }
  else
  {
    sasirmaGoz();
  }

  // OTONOM DAVRANIŞ

  if (mesafe > 35)
  {
    lcd.setCursor(0,0);
    lcd.print("DEVRIYE MODU   ");

    lcd.setCursor(0,1);
    lcd.print("YOL TEMIZ      ");
    engelSayaci = 0;
    ileri();
  }
  else
  {
    engelSayaci++;

    dur();

    lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("ENGEL TESPIT");

  lcd.setCursor(0,1);
  lcd.print("DURULDU");

  delay(300);

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("ROTA ANALIZ");

  lcd.setCursor(0,1);
  lcd.print("SAG DONUS");

  delay(150);

  // 90 dereceye yakin donus
  sagaDon();
  delay(350);

  dur();

  delay(150);

  float yeniMesafe = mesafeOku();

  if(yeniMesafe <= 0)
  {
    yeniMesafe = 999;
  }

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("MESAFE");

  lcd.setCursor(0,1);
  lcd.print((int)yeniMesafe);
  lcd.print(" cm");

  delay(300);

// Hala engel varsa tekrar saga don
while(yeniMesafe < 35)
{
    engelSayaci++;

    if(engelSayaci >= 3)
  {
    lcd.clear();

    lcd.setCursor(0,0);
    lcd.print("GERI MANEVRA");

    lcd.setCursor(0,1);
    lcd.print("SIKISMA MODU");

    geri();
    delay(500);

    dur();

    delay(300);

    engelSayaci = 0;
  }

  lcd.clear();

  lcd.setCursor(0,0);
  lcd.print("YOL KAPALI");

  lcd.setCursor(0,1);
  lcd.print("TEKRAR DON");

  sagaDon();
  delay(350);

  dur();

  delay(300);

  yeniMesafe = mesafeOku();

  if(yeniMesafe <= 0)
  {
    yeniMesafe = 999;
  }
}

lcd.clear();

lcd.setCursor(0,0);
lcd.print("YENI ROTA");

lcd.setCursor(0,1);
lcd.print("BULUNDU");

delay(500);

  }

  Serial.print("Mesafe = ");
  Serial.println(mesafe);

  delay(50);
}