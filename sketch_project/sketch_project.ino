// Include the necessary libraries
#include "esp_camera.h"  // ESP32 Camera library
#include <FS.h>          // File System library for ESP32
#include <SD_MMC.h>      // SD Card library for ESP32

// Define the GPIO numbers for the camera and other components
#define PWDN_GPIO_NUM 32
#define RESET_GPIO_NUM -1
#define XCLK_GPIO_NUM 0
#define SIOD_GPIO_NUM 26
#define SIOC_GPIO_NUM 27
#define Y9_GPIO_NUM 35
#define Y8_GPIO_NUM 34
#define Y7_GPIO_NUM 39
#define Y6_GPIO_NUM 36
#define Y5_GPIO_NUM 21
#define Y4_GPIO_NUM 19
#define Y3_GPIO_NUM 18
#define Y2_GPIO_NUM 5
#define VSYNC_GPIO_NUM 25
#define HREF_GPIO_NUM 23
#define PCLK_GPIO_NUM 22
#define PIR_GPIO_NUM 33  // PIR (motion) sensor
#define BUZZER_PIN 4     // Buzzer

// Variable to keep track of whether motion was detected
bool isMotionDetected = false;

// This function runs once when you turn on your ESP32
void setup() {
  // Start the serial communication with the computer
  Serial.begin(115200);

  // Configure the camera settings
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;  // Format of the picture

  // Check if the ESP32 has PSRAM
  if (psramFound()) {
    config.frame_size = FRAMESIZE_UXGA;  // Size of the picture
    config.jpeg_quality = 10;            // Quality of the picture
    config.fb_count = 2;
  } else {
    config.frame_size = FRAMESIZE_SVGA;
    config.jpeg_quality = 12;
    config.fb_count = 1;
  }

  // Initialize the camera
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x", err);
    return;
  }

  // Initialize the SD card
  SD_MMC.begin();
  Serial.println("SD Card initialized");

  // Configure the PIR sensor as an input
  pinMode(PIR_GPIO_NUM, INPUT);
}

// This function loops forever after the setup() function has run
void loop() {
  // If the PIR sensor detects motion and no motion was detected previously
  if (digitalRead(PIR_GPIO_NUM) == HIGH && !isMotionDetected) {
    isMotionDetected = true;

    // Make the buzzer sound
    tone(BUZZER_PIN, 2000);  // 2000 Hz

    // Capture a picture with the camera
    camera_fb_t *fb = NULL;
    fb = esp_camera_fb_get();
    if (!fb) {
      Serial.println("Camera capture failed");
      return;
    }

    // Create a unique filename for the picture
    char path[32];
    sprintf(path, "/picture%d.jpg", random(1000, 9999));

    // Open the file on the SD card
    fs::FS &fs = SD_MMC;
    File file = fs.open(path, FILE_WRITE);
    if (!file) {
      Serial.println("Failed to open file in writing mode");
    } else {
      // Write the picture to the file
      file.write(fb->buf, fb->len);  // payload (image), payload length
      Serial.printf("Saved file to path: %s\n", path);
    }
    // Close the file
    file.close();

    // Return the frame buffer back to the camera driver
    esp_camera_fb_return(fb);
  }
  // If the PIR sensor does not detect motion
  else if (digitalRead(PIR_GPIO_NUM) == LOW) {
    isMotionDetected = false;

    // Stop the buzzer sound
    noTone(BUZZER_PIN);
  }
}