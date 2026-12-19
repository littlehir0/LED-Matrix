#include <Wire.h>
#include <Adafruit_LIS3DH.h>
#include <Adafruit_Sensor.h>

Adafruit_LIS3DH lis = Adafruit_LIS3DH();

const int NUMBER_OF_SAMPLES = 20;
const char* axisName[3] = {"+X", "+Y", "+Z"};
float offsets[3];

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println();
  
  if (!lis.begin(0x19)) {   
    Serial.println("Check Wiring");
    while (1) yield();
  }
  
  Serial.println("LIS3DH connected!");
  lis.setRange(LIS3DH_RANGE_2_G);

  sensors_event_t event;
  float records[3];

  for(int i=0; i<3; i++){
    Serial.print("Place sensor facing: ");
    Serial.print(axisName[i]);
    Serial.println(" up, send 'y': ");
    Serial.flush();
    while(true){
      if(Serial.available() > 0){
        String input = Serial.readStringUntil('\n');
        input.trim();

        if(input == "y"){
          float sum = 0;
          for(int j=0; j<NUMBER_OF_SAMPLES; j++){
            lis.getEvent(&event);

            if(i==0){ sum += event.acceleration.x; }
            if(i==1){ sum += event.acceleration.y; }
            if(i==2){ sum += event.acceleration.z; }

            delay(50);
          }
          sum /= float(NUMBER_OF_SAMPLES);
          records[i] = sum;
          Serial.print("Recorded: ");
          Serial.println(sum);
          break;
        } else {
          Serial.println("Send 'y' when its done");
        }
      }
      yield();
    }
  }

  Serial.println();
  Serial.println("Calibration done!");
  Serial.println(" ___________________________________ ");
  Serial.println("| Axis \t| Record \t| Offset\t|");
  Serial.println("|------|--------------|-------------|");
  for(int i=0; i<3; i++){
    offsets[i] = SENSORS_GRAVITY_EARTH - records[i];
    Serial.print("| ");
    Serial.print(axisName[i]);
    Serial.print(" \t| ");
    Serial.print(records[i]);
    Serial.print("\tm/s^2 \t| ");
    Serial.print(offsets[i]);
    Serial.println("  \t|");
  }
  Serial.println("-------------------------------------");
  Serial.println("To turn on realtime test, send 'y': ");
}
String cmd;
void loop() {

  while(Serial.available() > 0){
    cmd = Serial.readStringUntil('\n');
    cmd.trim();
  }


  if(cmd == "y"){
      delay(500);
      float realtime[3];
      
      sensors_event_t event;
      lis.getEvent(&event);

      realtime[0] = event.acceleration.x + offsets[0];
      realtime[1] = event.acceleration.y + offsets[1];
      realtime[2] = event.acceleration.z + offsets[2];

      for(int i=0; i<3; i++){
        Serial.print(axisName[i]);
        Serial.print("=");
        Serial.print(realtime[i]);
        Serial.print(",");
      }
      Serial.println();
  } else {

  }
}

