//#include <LiquidCrystal.h> //include the lcd library
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// **Sensor Pins**
#define PH_SENSOR_PIN A0
#define TDS_SENSOR_PIN A1
#define WATER_LEVEL_PIN 6
#define LED_PIN 13

// **TDS Constants**
#define VREF 5.0
#define SCOUNT 30


int analogBuffer[SCOUNT];  
float averageVoltage = 0, tdsValue = 0, temperature = 25;

// initialize the library by associating any needed LCD interface pin
// with the arduino pin number it is connected to
//need to set this up correctly with the actual pins its connected to
//const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
//LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

LiquidCrystal_I2C lcd(0x27, 16, 2); // set the LCD address to 0x27 for a 16 chars and 2 line display

void setup() {
    Serial.begin(9600);
    pinMode(LED_PIN, OUTPUT);
    pinMode(WATER_LEVEL_PIN, INPUT_PULLUP);
    pinMode(TDS_SENSOR_PIN, INPUT);
    /*
    lcd.begin(16, 2); //sets up lcd's number of columns and rows
    lcd.print("I Work!"); //test to see if display is working properly
    */
    lcd.init();  //initialize the lcd
    lcd.backlight();  //open the backlight
}

void loop() {

    
    // Calculate pH value
    float pH_value = ph * voltage;

    //int pH_sensor_value = analogRead(PH_SENSOR_PIN);
    //float pH_voltage = pH_sensor_value * (5.0 / 1024.0);
    //float pH_voltage = pH_sensor_value;
    //float pH_value = 7 + (2.5 - pH_voltage) / 0.1841;
    //float pH_value = 7 + (pH_voltage - 2.5) / -0.167;

    // **Read Water Level Sensor Data**
    //int water_level = digitalRead(WATER_LEVEL_PIN);

    // **Read TDS Sensor Data**
    for (int i = 0; i < SCOUNT; i++) {
        analogBuffer[i] = analogRead(TDS_SENSOR_PIN);
    }
    averageVoltage = getMedianNum(analogBuffer, SCOUNT) * (float)VREF / 1024.0;
    float compensationCoefficient = 1.0 + 0.02 * (temperature - 25.0);
    float compensationVoltage = averageVoltage / compensationCoefficient;
    tdsValue = (133.42 * compensationVoltage * compensationVoltage * compensationVoltage
                - 255.86 * compensationVoltage * compensationVoltage
                + 857.39 * compensationVoltage) * 0.5;

    // **Print Sensor Data**
    Serial.print("pH: ");
    Serial.print(pH_value, 2);\
    Serial.print(" | TDS: ");
    Serial.print(tdsValue, 0);
    Serial.println(" ppm");

    lcd.setCursor(0, 0); //sets cursor of lcd interface to column 0, line/row 1
    lcd.print("pH Value: "); //if this works correctly, could be used to print out all data on a display while we work on uploading data to the cloud. Could also
    //be nice to still have when cloud works, as anyone in person can read data immediately
    lcd.print(pH_value);
    lcd.setCursor(0, 1);
    lcd.print("TDS Value: ");
    lcd.print(tdsValue);
    delay(1000);  // Read sensors every second

    // lcd.setCursor(3, 0); // set the cursor to column 3, line 0
    // lcd.print("SunFounder");  // Print a message to the LCD
  
    // lcd.setCursor(2, 1); // set the cursor to column 2, line 1
    // lcd.print("Hello, World!");  // Print a message to the LCD.
}

// **Median Filter for Noise Reduction**
int getMedianNum(int bArray[], int iFilterLen) {
    int bTab[iFilterLen];
    for (byte i = 0; i < iFilterLen; i++)
        bTab[i] = bArray[i];

    int i, j, bTemp;
    for (j = 0; j < iFilterLen - 1; j++) {
        for (i = 0; i < iFilterLen - j - 1; i++) {
            if (bTab[i] > bTab[i + 1]) {
                bTemp = bTab[i];
                bTab[i] = bTab[i + 1];
                bTab[i + 1] = bTemp;
            }
        }
    }
    if ((iFilterLen & 1) > 0)
        bTemp = bTab[(iFilterLen - 1) / 2];
    else
        bTemp = (bTab[iFilterLen / 2] + bTab[iFilterLen / 2 - 1]) / 2;

    return bTemp;


}

