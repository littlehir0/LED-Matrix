#include "main.h"

Adafruit_NeoPixel matrix(NUMBER_OF_PIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);
Adafruit_LIS3DH lis = Adafruit_LIS3DH();

uint16_t xyToIndex(uint8_t x, uint8_t y);

void setup() {
    Serial.begin(115200);
    matrix.begin();
    matrix.setBrightness(MAX_BRIGTNESS);
    matrix.show();

    if (!lis.begin(LIS_ADD)) {   
        Serial.println("Check Wiring");
        while(1){
            matrix.fill(matrix.Color(125, 0, 0), 0, 16);
            matrix.show();
            delay(100);
            matrix.fill(matrix.Color(0, 0, 0), 0, 16);
            matrix.show();
            delay(100);
            matrix.fill(matrix.Color(125, 0, 0), 0, 16);
            matrix.show();
            delay(100);
            matrix.fill(matrix.Color(0, 0, 0), 0, 16);
            matrix.show();
            delay(1500);
        }
    }
  
    Serial.println("LIS3DH connected!");
    lis.setRange(LIS3DH_RANGE_2_G);

    
    matrix.fill(matrix.Color(0, 128, 0), 0, 16);
    matrix.show();
    delay(1000);
}

float x_smothing[20];
float y_smothing[20];
float z_smothing[20];
int i = 0;

void loop() {

    if(i>=20){ i = 0; }

    sensors_event_t event;
    lis.getEvent(&event);

    float z_acc = abs(event.acceleration.z);
    float x_acc = abs(event.acceleration.x);
    float y_acc = abs(event.acceleration.y);

    x_smothing[i] = x_acc;
    y_smothing[i] = y_acc;
    z_smothing[i] = z_acc;

    float x_smoothed = 0;
    float y_smoothed = 0;
    float z_smoothed = 0;
    for(int j=0; j<20; j++){
        x_smoothed += x_smothing[j];
        y_smoothed += y_smothing[j];
        z_smoothed += z_smothing[j];
    }

    x_smoothed /= 20.0f;
    y_smoothed /= 20.0f;
    z_smoothed /= 20.0f;
    

    uint8_t r = constrain((int)((x_smoothed / 9.8f) * 255.0f), 0, 255);
    uint8_t g = constrain((int)((y_smoothed / 9.8f) * 255.0f), 0, 255);
    uint8_t b = constrain((int)((z_smoothed / 9.8f) * 255.0f), 0, 255);


    matrix.fill(matrix.Color(r, g, b), 0, 16);
    matrix.show();

    Serial.print(x_smoothed);
    Serial.print(", ");
    Serial.print(y_smoothed);
    Serial.print(", ");
    Serial.println(z_smoothed);
    // Serial.print(", ");
    // Serial.print(r);
    // Serial.print(", ");
    // Serial.print(g);
    // Serial.print(", ");
    // Serial.println(b);

    i++;
    delay(10);
}



uint16_t xyToIndex(uint8_t x, uint8_t y){
    return y * MATRIX_WIDTH + x;
}