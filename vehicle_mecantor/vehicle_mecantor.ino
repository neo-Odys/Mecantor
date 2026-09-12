
#include <esp_now.h>
#include <WiFi.h>


const int IN1_L_PRZOD = 4;
const int IN2_L_PRZOD = 5;
const int IN3_R_PRZOD = 6;
const int IN4_R_PRZOD = 7;

const int IN1_L_TYL = 11;
const int IN2_L_TYL = 12;
const int IN3_R_TYL = 13;
const int IN4_R_TYL = 14;

const int MAX_PWM = 160; 

typedef struct struct_message {
  int8_t left_front;
  int8_t right_front;
  int8_t left_back;
  int8_t right_back;

} struct_message;

struct_message myData;

void setMotor(int pin1, int pin2, int speed) {
  speed = constrain(speed, -100, 100);
  int pwm = map(abs(speed), 0, 100, 0, MAX_PWM);
  
  if (speed > 0) {
    analogWrite(pin1, pwm);
    analogWrite(pin2, 0); 
  } else if (speed < 0) {
    analogWrite(pin1, 0); 
    analogWrite(pin2, pwm);
  } else {
    analogWrite(pin1, 0); 
    analogWrite(pin2, 0); 
  }
}

// callback function that will be executed when data is received
void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  memcpy(&myData, incomingData, sizeof(myData));
  Serial.print("Bytes received: ");
  Serial.println(len);
  Serial.print("left_front: ");
  Serial.println(myData.left_front);
  Serial.print("right_front: ");
  Serial.println(myData.right_front);
  Serial.print("left_back: ");
  Serial.println(myData.left_back);
  Serial.print("right_back: ");
  Serial.println(myData.right_back);
  
  
  setMotor(IN1_L_PRZOD, IN2_L_PRZOD, myData.left_front);
  setMotor(IN3_R_PRZOD, IN4_R_PRZOD, myData.right_front);
  setMotor(IN1_L_TYL, IN2_L_TYL, myData.left_back);
  setMotor(IN3_R_TYL, IN4_R_TYL, myData.right_back);
  
}

void setup() {

  Serial.begin(115200);
  
  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  

  esp_now_register_recv_cb(esp_now_recv_cb_t(OnDataRecv));
  int pins[] = {
    IN1_L_PRZOD, IN2_L_PRZOD, IN3_R_PRZOD, IN4_R_PRZOD,
    IN1_L_TYL, IN2_L_TYL, IN3_R_TYL, IN4_R_TYL
  };
  
  for (int i = 0; i < 8; i++) {
    pinMode(pins[i], OUTPUT);
    analogWrite(pins[i], 0); 
  }
}


void loop() {

}
