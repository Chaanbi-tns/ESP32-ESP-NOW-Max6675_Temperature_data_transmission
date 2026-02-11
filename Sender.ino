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
#include <Arduino.h>
#include <max6675.h>
//Sensor declaration pins
#define SLK 13
#define CS 12
#define SO 14
MAX6675 thermocouple(SLK,CS,SO);
// ESP32 reciver MAC Address for example a8:42:e3:9e:97:a8 is configured like below
uint8_t broadcastAddress[] = {0xA8, 0x42, 0xE3, 0x9E, 0x97, 0xA8};
//Mac adress a8:42:e3:9e:97:a8
// Structure example to send data
// Must match the receiver structure
typedef struct Temperature_Data {
  float T;
  int n;
} Temperature_Data;

// Create a struct_message called myData
Temperature_Data Data;

esp_now_peer_info_t peerInfo;

// callback when data is sent
void OnDataSent(const wifi_tx_info_t *info, esp_now_send_status_t status)
 {
  Serial.print("\r\nLast Packet Send Status:\t");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
}
 
void setup() {
  // Init Serial Monitor
  Serial.begin(115200);
 
  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Once ESPNow is successfully Init, we will register for Send CB to
  // get the status of Transmitted packet
  esp_now_register_send_cb(OnDataSent);
  
  // Register peer
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
  
  // Add peer        
  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("Failed to add peer");
    return;
  }
}
 
void loop() {
  //READING TEMPERATURE 
  //T=thermocouple.readCelsius();
  if (Data.T<0) return ;
  // Set values to send
  //strcpy(Data.T, "This is temperature");
  Data.T=thermocouple.readCelsius();
  
  
  // Send message via ESP-NOW
  esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &Data, sizeof(Data));
   
  if (result == ESP_OK) {
    Serial.println("Sent with success");
  }
  else {
    Serial.println("Error sending the data");
  }
  delay(2000);
}