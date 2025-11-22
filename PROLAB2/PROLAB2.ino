#include <LiquidCrystal.h>

#define MOTOR_BUTTON 2
#define EMNIYET_KEMERI_BUTTON 3
#define KAPI_SWITCH 4
#define LCD_RS 5
#define LCD_EN 6
#define LCD_D4 7
#define LCD_D5 8
#define LCD_D6 9
#define LCD_D7 10
#define KIRMIZI_LED 11
#define MAVI_LED 12
#define SARI_LED 13
#define RGB_KIRMIZI 14
#define RGB_YESIL 19
#define RGB_MAVI 20
#define BUZZER 15
#define MOTOR_PWM 16
#define MOTOR_IN1 17
#define MOTOR_IN2 18
#define FAN_PWM 44
#define FAN_IN1 22
#define FAN_IN2 23
#define SICAKLIK_SENSOR A0
#define LDR_SENSOR A1
#define YAKIT_POT A2

LiquidCrystal lcd(LCD_RS, LCD_EN, LCD_D4, LCD_D5, LCD_D6, LCD_D7);

bool motorCalisiyor = false;
float sicaklik = 0;
int ldrDegeri = 0;
int yakitSeviyesi = 0;
const int SICAKLIK_ESIGI = 25;
const int LDR_ESIGI = 250;
const int YAKIT_DUSUK = 10;
const int YAKIT_KRITIK = 5;
unsigned long oncekiYanimSonumZamani = 0;
bool sariLedDurumu = LOW;
const long YANIM_SONUM_ARALIGI = 50;
String sonLcdMesaji = "";

bool emniyetKemeriTakili = false;
bool sonEmniyetKemeriButonDurumu = HIGH;

void setup() {
  pinMode(MOTOR_BUTTON, INPUT_PULLUP);
  pinMode(EMNIYET_KEMERI_BUTTON, INPUT_PULLUP);
  pinMode(KAPI_SWITCH, INPUT_PULLUP);
  pinMode(KIRMIZI_LED, OUTPUT);
  pinMode(MAVI_LED, OUTPUT);
  pinMode(SARI_LED, OUTPUT);
  pinMode(RGB_KIRMIZI, OUTPUT);
  pinMode(RGB_YESIL, OUTPUT);
  pinMode(RGB_MAVI, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(MOTOR_PWM, OUTPUT);
  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);
  pinMode(FAN_PWM, OUTPUT);
  pinMode(FAN_IN1, OUTPUT);
  pinMode(FAN_IN2, OUTPUT);

  digitalWrite(KIRMIZI_LED, LOW);
  digitalWrite(MAVI_LED, LOW);
  digitalWrite(SARI_LED, LOW);
  digitalWrite(RGB_KIRMIZI, LOW);
  digitalWrite(RGB_YESIL, LOW);
  digitalWrite(RGB_MAVI, LOW);
  digitalWrite(BUZZER, LOW);
  digitalWrite(MOTOR_IN1, LOW);
  digitalWrite(MOTOR_IN2, LOW);
  analogWrite(MOTOR_PWM, 0);
  digitalWrite(FAN_IN1, LOW);
  digitalWrite(FAN_IN2, LOW);
  analogWrite(FAN_PWM, 0);

  lcd.begin(16, 2);
  lcd.clear();

  digitalWrite(KIRMIZI_LED, HIGH);
  delay(2000);
  digitalWrite(KIRMIZI_LED, LOW);
}

void lcdGuncelle(String satir1, String satir2 = "") {
  String mesaj = satir1 + "\n" + satir2;
  if (mesaj != sonLcdMesaji) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(satir1);
    lcd.setCursor(0, 1);
    lcd.print(satir2);
    sonLcdMesaji = mesaj;
  }
}

void motoruDurdur() {
  motorCalisiyor = false;
  digitalWrite(MOTOR_IN1, LOW);
  digitalWrite(MOTOR_IN2, LOW);
  analogWrite(MOTOR_PWM, 0);
}

void motoruCalistir() {
  motorCalisiyor = true;
  digitalWrite(MOTOR_IN1, HIGH);
  digitalWrite(MOTOR_IN2, LOW);
  analogWrite(MOTOR_PWM, 255);
}

void fanKontrol(bool durum) {
  if (durum) {
    digitalWrite(FAN_IN1, HIGH);
    digitalWrite(FAN_IN2, LOW);
    analogWrite(FAN_PWM, 255);
  } else {
    digitalWrite(FAN_IN1, LOW);
    digitalWrite(FAN_IN2, LOW);
    analogWrite(FAN_PWM, 0);
  }
}

void loop() {
  sicaklik = (analogRead(SICAKLIK_SENSOR) * 5.0 / 1023.0) * 100.0;
  ldrDegeri = analogRead(LDR_SENSOR);
  yakitSeviyesi = map(analogRead(YAKIT_POT), 0, 1023, 0, 100);

  int emniyetKemeriButonDurumu = digitalRead(EMNIYET_KEMERI_BUTTON);
  
  if (emniyetKemeriButonDurumu != sonEmniyetKemeriButonDurumu) {
    if (emniyetKemeriButonDurumu == LOW) {
      emniyetKemeriTakili = !emniyetKemeriTakili;
    }
    delay(50);
  }
  sonEmniyetKemeriButonDurumu = emniyetKemeriButonDurumu;

  if (yakitSeviyesi == 0) {
    motoruDurdur();
    digitalWrite(KIRMIZI_LED, LOW);
    digitalWrite(MAVI_LED, LOW);
    digitalWrite(SARI_LED, LOW);
    digitalWrite(RGB_KIRMIZI, LOW);
    digitalWrite(RGB_YESIL, LOW);
    digitalWrite(RGB_MAVI, LOW);
    digitalWrite(BUZZER, LOW);
    lcdGuncelle("Yakit Bitti", "Motor Durdu");
    return;
  }

  if (digitalRead(KAPI_SWITCH) == HIGH) {
    motoruDurdur();
    digitalWrite(RGB_KIRMIZI, HIGH);
    digitalWrite(RGB_YESIL, LOW);
    digitalWrite(RGB_MAVI, HIGH);
    digitalWrite(KIRMIZI_LED, LOW);
    digitalWrite(BUZZER, LOW);
    lcdGuncelle("Uyari: Kapi Acik", "Motor Calismaz");
    return;
  } else {
    digitalWrite(RGB_KIRMIZI, LOW);
    digitalWrite(RGB_YESIL, LOW);
    digitalWrite(RGB_MAVI, LOW);
  }

  if (!emniyetKemeriTakili) {
    digitalWrite(KIRMIZI_LED, HIGH);
    digitalWrite(BUZZER, HIGH);
    motoruDurdur();
    lcdGuncelle("Emniyet Kemeri", "Takili Degil!");
    return;
  } else {
    digitalWrite(KIRMIZI_LED, LOW);
    digitalWrite(BUZZER, LOW);
    if (digitalRead(MOTOR_BUTTON) == LOW) {
      if (!motorCalisiyor) {
        motoruCalistir();
      }
    }
  }

  if (sicaklik > SICAKLIK_ESIGI) {
    fanKontrol(true);
    lcdGuncelle(String("Sicaklik: ") + sicaklik + "C", "Klima Acildi");
    return;
  } else {
    fanKontrol(false);
    if (!motorCalisiyor) {
      motoruDurdur();
    }
  }

  if (yakitSeviyesi <= YAKIT_KRITIK) {
    unsigned long mevcutZaman = millis();
    if (mevcutZaman - oncekiYanimSonumZamani >= YANIM_SONUM_ARALIGI) {
      sariLedDurumu = !sariLedDurumu;
      digitalWrite(SARI_LED, sariLedDurumu);
      oncekiYanimSonumZamani = mevcutZaman;
    }
    lcdGuncelle("Kritik: Yakit Az", String("Seviye: %") + yakitSeviyesi);
    return;
  } else if (yakitSeviyesi <= YAKIT_DUSUK) {
    digitalWrite(SARI_LED, HIGH);
    lcdGuncelle("Uyari: Yakit Dusuk", String("Seviye: %") + yakitSeviyesi);
    return;
  } else {
    digitalWrite(SARI_LED, LOW);
  }

  if (ldrDegeri <= LDR_ESIGI) {
    digitalWrite(MAVI_LED, HIGH);
    lcdGuncelle("Farlar Acik");
    return;
  } else {
    digitalWrite(MAVI_LED, LOW);
    lcdGuncelle("Farlar Kapandi");
    return;
  }

  if (motorCalisiyor) {
    lcdGuncelle("Motor Calisiyor");
  } else {
    lcdGuncelle("");
  }

  delay(100);
}