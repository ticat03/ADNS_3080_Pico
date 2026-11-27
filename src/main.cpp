#include <Arduino.h>
#include <SPI.h>

#include <ADNS3080.h>
#include <gs.h>

#define PIN_RESET 14
#define PIN_CS    17

ADNS3080 <PIN_RESET, PIN_CS> sensor;

double theta_estim = 0.0;

void setup() {
  sensor.setup();
  Serial.begin(115200);
  while (!Serial) {};
}

void loop() {
  // Array to store frame
  uint8_t frame[ADNS3080_PIXELS][ADNS3080_PIXELS];    // The number of pixels are included in the header file. Nx = Ny = 30

  // Retrieve frame
  sensor.frameCapture(frame);

  // Scan axes and display pixel
  for(int n = 0; n < ADNS3080_PIXELS; n++) {
    for(int m = 0; m < ADNS3080_PIXELS; m++) {
      Serial.write(frame[n][m]);
      image[n][m] = (frame[n][m] & 0b00111111);
    }
  }

  // Estimate theta
  theta_estim = theta();
  Serial.println(theta_estim, 2);
}
