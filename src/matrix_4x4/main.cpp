#include "main.h"

Adafruit_NeoPixel matrix(NUMBER_OF_PIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);
Adafruit_LIS3DH lis = Adafruit_LIS3DH();

#define AVG_FILTER  50

float x_values[AVG_FILTER];
float y_values[AVG_FILTER];
float z_values[AVG_FILTER];

float xyz_smooth[3];

uint16_t xyToIndex(uint8_t x, uint8_t y);
void xyzFill(float r, float g, float b);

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
}

int i = 0;

void loop() {

    if(i>=AVG_FILTER){ i = 0; }

    sensors_event_t event;
    lis.getEvent(&event);

    x_values[i] = abs(event.acceleration.x);
    y_values[i] = abs(event.acceleration.y);
    z_values[i] = abs(event.acceleration.z);

    for(int j=0; j<AVG_FILTER; j++){
        xyz_smooth[0] += x_values[j];
        xyz_smooth[1] += y_values[j];
        xyz_smooth[2] += z_values[j];
    }

    xyz_smooth[0] /= AVG_FILTER;
    xyz_smooth[1] /= AVG_FILTER;
    xyz_smooth[2] /= AVG_FILTER;
    

    xyzFill(xyz_smooth[0], xyz_smooth[1], xyz_smooth[2]);

    Serial.print(xyz_smooth[0]);
    Serial.print(", ");
    Serial.print(xyz_smooth[1]);
    Serial.print(", ");
    Serial.println(xyz_smooth[2]);

    i++;
    delay(10);
}



uint16_t xyToIndex(uint8_t x, uint8_t y){
    return y * MATRIX_WIDTH + x;
}
void xyzFill(float r, float g, float b){
    uint8_t red = constrain((int)((r / SENSORS_GRAVITY_EARTH) * 255.0f), 0, 255);
    uint8_t green = constrain((int)((g / SENSORS_GRAVITY_EARTH) * 255.0f), 0, 255);
    uint8_t blue = constrain((int)((b / SENSORS_GRAVITY_EARTH) * 255.0f), 0, 255);

    matrix.fill(matrix.Color(red, green, blue), 0, NUMBER_OF_PIXELS);
    matrix.show();
}