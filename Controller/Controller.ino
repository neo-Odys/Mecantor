#include <esp_now.h>
#include <WiFi.h>
#include "credentials.h" 


typedef struct struct_message {
  int8_t left_front;
  int8_t right_front;
  int8_t left_back;
  int8_t right_back;
} struct_message;

struct_message myData;

esp_now_peer_info_t peerInfo;

long randNumber;

// callback when data is sent
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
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
  // get the status of Trasnmitted packet
  esp_now_register_send_cb(esp_now_send_cb_t(OnDataSent));
  
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
  
  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("Failed to add peer");
    return;
  }

  
}
bool wyslamZero = false;

const int joystick_move_x_pin = 4; 
const int joystick_move_y_pin = 5;


void loop() {
  if(wyslamZero){
    myData.left_front = 0;
    myData.right_front  = 0;
    myData.left_back  = 0;
    myData.right_back= 0;
    wyslamZero = false;
  }else{
    myData.left_front = random(-100,100);
    myData.right_front  = random(-100,100);
    myData.left_back  = random(-100,100);
    myData.right_back  = random(-100, 100);
    wyslamZero = true;

  }
  
  // Send message via ESP-NOW
  esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
   
  if (result == ESP_OK) {
    Serial.println("Sent with success");
  }
  else {
    Serial.println("Error sending the data");
  }
  
  /*
  int x_adc_val, y_adc_val; 
  float x_volt, y_volt;
  x_adc_val = analogRead(joystick_move_x_pin); 
  y_adc_val = analogRead(joystick_move_y_pin);
  x_volt = ( ( x_adc_val * 3.3 ) / 4095 );  
  y_volt = ( ( y_adc_val * 3.3 ) / 4095 ); 
  Serial.print("X_Voltage = ");
  Serial.print(x_volt);
  Serial.print("\t");
  Serial.print("Y_Voltage = ");
  Serial.println(y_volt);
  */
  delay(3000);
}