#include <Arduino.h>
#include <SPI.h>

#include <ADNS3080.h>
#include <gs.h>

#define PIN_RESET 14
#define PIN_CS    17

void rotate(uint8_t img[ADNS3080_PIXELS][ADNS3080_PIXELS], uint8_t result[ADNS3080_PIXELS][ADNS3080_PIXELS], double theta);

ADNS3080 <PIN_RESET, PIN_CS> sensor;

double theta_estim = 0.0;

uint8_t frame[ADNS3080_PIXELS][ADNS3080_PIXELS];
uint8_t rotated_frame[ADNS3080_PIXELS][ADNS3080_PIXELS];

void setup() {
  sensor.setup();
  Serial.begin(115200);
  while (!Serial) {};
}

void loop() {
  // Retrieve frame
  sensor.frameCapture(frame);

  // Copy frame for theta estimation
  for (int n = 0; n < ADNS3080_PIXELS; n++) {
    for (int m = 0; m < ADNS3080_PIXELS; m++) {
      image[n][m] = (frame[n][m] & 0b00111111);
    }
  }

  // Estimate theta
  theta_estim = theta();
  Serial.println(theta_estim, 2);
  rotate(frame, rotated_frame, theta_estim * M_PI / 180);

  // Send rotated frame to the serial port
  for (int n = 0; n < ADNS3080_PIXELS; n++) {
    for (int m = 0; m < ADNS3080_PIXELS; m++) {
      Serial.write(rotated_frame[n][m]);
    }
  }
}

void rotate(uint8_t img[ADNS3080_PIXELS][ADNS3080_PIXELS], uint8_t result[ADNS3080_PIXELS][ADNS3080_PIXELS], double theta) {
  double u_img_d;
  double v_img_d;
  int u_img;
  int v_img;
  double u_center = ADNS3080_PIXELS / 2;
  double v_center = ADNS3080_PIXELS / 2;
  double error = 1e-4;

  bool u_img_integer;
  bool v_img_integer;

  for (int u = 0; u < ADNS3080_PIXELS; u++) {
    for (int v = 0; v < ADNS3080_PIXELS; v++) {
      u_img_integer = false;
      v_img_integer = false;

      // Map coordinates in the new image to the old image
      u_img_d = cos(theta) * (u - u_center) - sin(theta) * (v - v_center) + u_center;
      v_img_d = sin(theta) * (u - u_center) + cos(theta) * (v - v_center) + v_center;

      // Verify if any on the coordinates fall in an integer value
      if (abs(u_img_d - floor(u_img_d + 0.5)) < error) {
        u_img_integer = true;
      }
      if (abs(v_img_d - floor(v_img_d + 0.5)) < error) {
        v_img_integer = true;
      }

      u_img = int(u_img_d);
      v_img = int(v_img_d);

      // Deal with out of bounds coordinates
      uint8_t img_window[2][2];
      bool u_bounded = (u_img < ADNS3080_PIXELS - 1 && u_img >= 0);
      bool v_bounded = (v_img < ADNS3080_PIXELS - 1 && v_img >= 0);

      if (u_bounded && v_bounded) {
        // In Bounds
        img_window[0][0] = img[u_img    ][v_img    ];
        img_window[1][0] = img[u_img + 1][v_img    ];
        img_window[0][1] = img[u_img    ][v_img + 1];
        img_window[1][1] = img[u_img + 1][v_img + 1];
      } else if (u_bounded && !v_bounded) {
        // Only v is out of bounds
        if (v_img == -1) {
          // Lower border
          img_window[0][0] = 0;
          img_window[1][0] = 0;
          img_window[0][1] = img[u_img    ][v_img + 1];
          img_window[1][1] = img[u_img + 1][v_img + 1];
        } else if (v_img == ADNS3080_PIXELS - 1) {
          // Upper border
          img_window[0][0] = img[u_img    ][v_img    ];
          img_window[1][0] = img[u_img + 1][v_img    ];
          img_window[0][1] = 0;
          img_window[1][1] = 0;
        } else {
          img_window[0][0] = 0;
          img_window[1][0] = 0;
          img_window[0][1] = 0;
          img_window[1][1] = 0;
        }
      } else if (!u_bounded && v_bounded) {
        // Only u is out of bounds
        if (u_img == -1) {
          // Lower border
          img_window[0][0] = 0;
          img_window[1][0] = img[u_img + 1][v_img    ];
          img_window[0][1] = 0;
          img_window[1][1] = img[u_img + 1][v_img + 1];
        } else if (u_img == ADNS3080_PIXELS - 1) {
          // Upper border
          img_window[0][0] = img[u_img    ][v_img    ];
          img_window[1][0] = 0;
          img_window[0][1] = img[u_img    ][v_img + 1];
          img_window[1][1] = 0;
        } else {
          img_window[0][0] = 0;
          img_window[1][0] = 0;
          img_window[0][1] = 0;
          img_window[1][1] = 0;
        }
      } else {
        img_window[0][0] = 0;
        img_window[1][0] = 0;
        img_window[0][1] = 0;
        img_window[1][1] = 0;
      }


      // Calculate new pixel
      if (!u_img_integer && !v_img_integer) {
        // None of the coordinates are integers -> Weighted average between both axis
        result[u][v] = (ceil(u_img_d) - u_img_d)     * (ceil(v_img_d) - v_img_d)     * img_window[0][0]
                     + (u_img_d + 1 - ceil(u_img_d)) * (ceil(v_img_d) - v_img_d)     * img_window[1][0]
                     + (ceil(u_img_d) - u_img_d)     * (v_img_d + 1 - ceil(v_img_d)) * img_window[0][1]
                     + (u_img_d + 1 - ceil(u_img_d)) * (v_img_d + 1 - ceil(v_img_d)) * img_window[1][1];

      } else if (u_img_integer && !v_img_integer) {
        // Only u_img is an integer             -> Weighted average on v axis
        result[u][v] = (ceil(v_img_d) - v_img_d)     * img_window[0][0]
                     + (v_img_d + 1 - ceil(v_img_d)) * img_window[0][1];

      } else if (!u_img_integer && v_img_integer) {
        // Only v_img is an integer             -> Weighted average on u axis
        result[u][v] = (ceil(u_img_d) - u_img_d)     * img_window[0][0]
                     + (u_img_d + 1 - ceil(u_img_d)) * img_window[1][0];

      } else {
        // Both coordinates are integers        -> Direct mapping
        result[u][v] = img[int(u_img)][int(v_img)];
      }
    }
  }
}