/*
  Rui Santos
  Complete project details at https://RandomNerdTutorials.com/esp-now-esp32-arduino-ide/
  
  Permission is hereby granted, free of charge, to any person obtaining a copy
  of this software and associated documentation files.
  
  The above copyright notice and this permission notice shall be included in all
  copies or substantial portions of the Software.
*/

#include <esp_now.h>
#include <WiFi.h>

// Structure example to receive data
// Must match the sender structure
typedef struct Temperature_Data {
  float T;
  int n;
} Temperature_Data;

// Create a struct_message called myData
Temperature_Data Data;

// callback function that will be executed when data is received
//void (*)(const esp_now_recv_info*, const unsigned char*, int)
void OnDataRecv(const esp_now_recv_info*, const unsigned char* incomingData, int len) {
  memcpy(&Data, incomingData, sizeof(Data));
  Serial.print("Data recieved: ");
  Serial.println(len);
  Serial.print("Temperature: ");
  Serial.println(Data.T);
  Serial.println();
}
 
void setup() {
  // Initialize Serial Monitor
  Serial.begin(115200);
  
  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  
  // Once ESPNow is successfully Init, we will register for recv CB to
  // get recv packer info
  esp_now_register_recv_cb(OnDataRecv);
}
 
void loop() {

}