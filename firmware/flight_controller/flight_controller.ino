#include <Wire.h>

#define PIN_CH1_ROLL 2
#define PIN_CH2_PITCH 3
#define PIN_CH3_THR 4
#define PIN_CH4_SW 5

#define I2C_SDA 8
#define I2C_SCL 9
#define MPU_ADDR 0x68

volatile uint32_t ch1_start = 0, ch2_start =0, ch3_start = 0, ch4_start = 0;
volatile uint16_t ch1_us = 1500;
volatile uint16_t ch2_us = 1500;
volatile uint16_t ch3_us = 1000;
volatile uint16_t ch4_us = 1000;




int16_t accX, accY, accZ;

int16_t gyroX, gyroY, gyroZ;

uint32_t last_print = 0;

void IRAM_ATTR isr_ch1 () {
  if (digitalRead(PIN_CH1_ROLL)) ch1_start = micros();
  else {
    uint32_t pw = micros() - ch1_start;
    if (pw >= 800 && pw <= 2200) ch1_us = pw;
  }

}

 void IRAM_ATTR isr_ch2() {
    if (digitalRead(PIN_CH2_PITCH)) ch2_start = micros();
    else {
        uint32_t pw = micros() - ch2_start;
        if (pw >= 800 && pw <= 2200) ch2_us = pw;

    }
 }

 void IRAM_ATTR isr_ch3 () {
    if (digitalRead(PIN_CH3_THR)) ch3_start = micros();
    else {
        uint32_t pw = micros() - ch3_start;
        if (pw >= 800 && pw <= 2200) ch3_us = pw;

    }
 }

 void IRAM_ATTR isr_ch4 () {
    if (digitalRead(PIN_CH4_SW)) ch4_start = micros();
    else {
        uint32_t pw = micros() - ch4_start;
        if (pw >= 800 && pw <= 2200) ch4_us = pw;

    }
 }


 void mpu_init() {
    Wire.begin(I2C_SDA, I2C_SCL);
    Wire.setClock(400000);
    
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x6B);
    Wire.write(0x00);  
    Wire.endTransmission(true);

    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x1A);
    Wire.write(0x03);
    Wire.endTransmission(true);

    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x1B);
    Wire.write(0x08);
    Wire.endTransmission(true);



    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x1C);
    Wire.write(0x08);
    Wire.endTransmission(true);
 }
 void mpu_read() {

    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x3B);
    Wire.endTransmission(false);
    Wire.requestFrom(MPU_ADDR, 14, true);

    if (Wire.available() < 14) return;

    accX = Wire.read() << 8 | Wire.read();
    accY = Wire.read() << 8 | Wire.read();
    accZ = Wire.read() << 8 | Wire.read();
    Wire.read(); Wire.read();
    gyroX = Wire.read() << 8 | Wire.read();
    gyroY = Wire.read() << 8 | Wire.read();
    gyroZ = Wire.read() << 8 | Wire.read();
 }

 void setup() {
    Serial.begin(115200);
    delay(500);

    pinMode(PIN_CH1_ROLL, INPUT);
    pinMode(PIN_CH2_PITCH, INPUT);
    pinMode(PIN_CH3_THR, INPUT);
    pinMode(PIN_CH4_SW, INPUT);
  
    attachInterrupt(digitalPinToInterrupt(PIN_CH1_ROLL), isr_ch1, CHANGE);
    attachInterrupt(digitalPinToInterrupt(PIN_CH2_PITCH), isr_ch2, CHANGE);
    attachInterrupt(digitalPinToInterrupt(PIN_CH3_THR), isr_ch3, CHANGE);
    attachInterrupt(digitalPinToInterrupt(PIN_CH4_SW), isr_ch4, CHANGE);

    mpu_init();
    Serial.println("Flight controller initialized.");

 }

 void loop() {
    mpu_read();
    if (millis() - last_print >= 100) {
        last_print = millis();
        Serial.print("CH1: "); Serial.print(ch1_us);
        Serial.print(" CH2: "); Serial.print(ch2_us);
        Serial.print(" CH3: "); Serial.print(ch3_us);
        Serial.print(" CH4: "); Serial.print(ch4_us);
        Serial.print(" | GX: "); Serial.print(gyroX);
        Serial.print(" GY: "); Serial.print(gyroY);
        Serial.print(" GZ: "); Serial.print(gyroZ);
        Serial.print(" | AX: "); Serial.print(accX);
        Serial.print(" AY: "); Serial.print(accY);
        Serial.print(" AZ: "); Serial.println(accZ);
    }
 }