#include "main.h"

Adafruit_NeoPixel matrix(NUMBER_OF_PIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);
Adafruit_LIS3DH lis = Adafruit_LIS3DH();

#define AVG_FILTER  50

float x_values[AVG_FILTER];
float y_values[AVG_FILTER];
float z_values[AVG_FILTER];

float xyz_smooth[3];

float ballPosition[2];
float ballMass = 0.01; //kg
float ballVelosity[2];

uint16_t xyToIndex(int x, int y);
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

    ballPosition[0] = 0.0f;
    ballPosition[1] = 0.0f;
}

int i = 0;

void loop() {

    if(i>=AVG_FILTER){ i = 0; }

    sensors_event_t event;
    lis.getEvent(&event);

    float x_acc = (-1)*event.acceleration.x;
    float y_acc = (-1)*event.acceleration.y;
    float z_acc = (-1)*event.acceleration.z;

    x_values[i] = x_acc + X_OFFSET * ((x_acc > 0)? -1 : 1);
    y_values[i] = y_acc + Y_OFFSET * ((y_acc > 0)? -1 : 1);
    z_values[i] = z_acc + Z_OFFSET * ((z_acc > 0)? -1 : 1);

    for(int j=0; j<AVG_FILTER; j++){
        xyz_smooth[0] += x_values[j];
        xyz_smooth[1] += y_values[j];
        xyz_smooth[2] += z_values[j];
    }

    xyz_smooth[0] /= AVG_FILTER;
    xyz_smooth[1] /= AVG_FILTER;
    xyz_smooth[2] /= AVG_FILTER;


    float alpha = atan2(xyz_smooth[0], xyz_smooth[3]);
    float theta = atan2(xyz_smooth[1], xyz_smooth[3]);

    ballVelosity[0] += xyz_smooth[0];
    ballVelosity[1] += xyz_smooth[1];
    ballPosition[0] += ballMass * ballVelosity[0];
    ballPosition[1] += ballMass * ballVelosity[1];

    if(ballPosition[0] <= 0.0f){
        ballPosition[0] = 0;
        if(ballVelosity[0] < 0.0f){
            ballVelosity[0] = 0;
        }
    } else if(ballPosition[0] >= MATRIX_WIDTH-1){
        ballPosition[0] = MATRIX_WIDTH-1;
        if(ballVelosity[0] > 0.0f){
            ballVelosity[0] = 0;
        }
    }

    if(ballPosition[1] <= 0.0f){
        ballPosition[1] = 0;
        if(ballVelosity[1] < 0.0f){
            ballVelosity[1] = 0;
        }
    } else if(ballPosition[1] >= MATRIX_HEIGHT-1){
        ballPosition[1] = MATRIX_HEIGHT-1;
        if(ballVelosity[1] > 0.0f){
            ballVelosity[1] = 0;
        }
    }
    
    matrix.clear();
    matrix.setPixelColor(xyToIndex((int)(ballPosition[0]), (int)(ballPosition[1])), matrix.Color(128, 128, 128));
    matrix.show();

    //xyzFill(xyz_smooth[0], xyz_smooth[1], xyz_smooth[2]);

    // Serial.print(xyz_smooth[0]);
    // Serial.print(", ");
    // Serial.print(xyz_smooth[1]);
    // Serial.print(", ");
    // Serial.print(xyz_smooth[2]);
    // Serial.print(", ");
    Serial.print(alpha * RAD_TO_DEG);
    Serial.print(", ");
    Serial.print(theta * RAD_TO_DEG);
    Serial.print(", ");
    Serial.print(ballVelosity[0]);
    Serial.print(", ");
    Serial.println(ballPosition[0]);
  

    i++;
    delay(10);
}



uint16_t xyToIndex(int x, int y){
    if(y%2){
        return y * MATRIX_WIDTH + (MATRIX_WIDTH - 1 - x);
    }
    return y * MATRIX_WIDTH + x;
}
void xyzFill(float r, float g, float b){
    uint8_t red = constrain((int)((r / SENSORS_GRAVITY_EARTH) * 255.0f), 0, 255);
    uint8_t green = constrain((int)((g / SENSORS_GRAVITY_EARTH) * 255.0f), 0, 255);
    uint8_t blue = constrain((int)((b / SENSORS_GRAVITY_EARTH) * 255.0f), 0, 255);

    matrix.fill(matrix.Color(red, green, blue), 0, NUMBER_OF_PIXELS);
    matrix.show();
}