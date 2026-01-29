#include <NewPing.h> // include NewPing library
#include <RunningMedian.h> //引入测量position中间值，就不用手动了

#define TOLERANCE 2 // Set ±2cm as the lower limit of the silent range
#define TRIG_PIN 7 
#define ECHO_PIN 8 
#define MAX_DISTANCE 100 // Maximum detection distance (unit: cm)
#define BUZZER_PIN 6
#define BUTTON_PIN 5 //Button control buzzer, can switch it of when user in library or some place cant have buzzer alert.

#define BLUE_PIN A5
#define GREEN_PIN A4
#define RED_PIN A3

NewPing sonar(TRIG_PIN, ECHO_PIN, MAX_DISTANCE); //  Initialize the NewPing object
RunningMedian samples = RunningMedian(5); // global define，put ouside the setup()

const int trigPin = 7;
const int echoPin = 8;
const int buzzerPin = 6;
const int buttonPin = 5; //add buzzer pin right there

long duration;
int standardPosition;
int realtimePosition;
int getMedianDistance();
int buttonState = 0; //test the button real-time state 
int lastButtonState = 0; //test the last time button state
bool buzzerState = false; //The buzzer status is disabled by default

void setup() {
pinMode(trigPin, OUTPUT);
pinMode(echoPin, INPUT);
Serial.begin(9600);
pinMode(BUZZER_PIN, OUTPUT);
pinMode(BUTTON_PIN, INPUT_PULLUP); //button is input mode, and enable the internal pull-up resistor

pinMode(RED_PIN, OUTPUT);
pinMode(BLUE_PIN, OUTPUT);
pinMode(GREEN_PIN, OUTPUT);

delay(2000); // Hold on a second so user can settle into right standard position
// standardPosition = sonar.ping_cm(); // 读取标准姿势下的距离 -- standardPosition也一样替换成下面那一句。减少误差
standardPosition = getMedianDistance();
Serial.print("Standard position (cm): ");
Serial.println(standardPosition);
}

void loop() {
  buttonState = digitalRead(buttonPin); //read the button state
  if (buttonState == LOW && lastButtonState == HIGH){
    delay (50);
    buzzerState = !buzzerState; //switch buzzer state
  }
  lastButtonState = buttonState; //save button current state

realtimePosition = getMedianDistance(); // realtimePosition = sonar.ping_cm(); 测realtimePosition距离句子替换成这一行了，取五次测量中间值而不是一次会更好
realtimePosition = constrain(realtimePosition, 5, 100);//Limit the distance from 5 to 100cm, to prevent mismeasurement within 5cm, and human is not here

// 测距 这个pulseIn手动控制信号、计算时间，而且更容易受到外部干扰，换成library更好，keep these lines is for remind myself
// digitalWrite(trigPin, LOW);
// delayMicroseconds(2);
// digitalWrite(trigPin, HIGH);
// delayMicroseconds(10);
// digitalWrite(trigPin, LOW);
// duration = pulseIn(echoPin, HIGH);
// realtimePosition = duration * 0.034 / 2;

Serial.print("reatimePosition: ");
Serial.print(realtimePosition);
Serial.println(" cm");

if (buzzerState && realtimePosition < standardPosition - TOLERANCE) { // tolerance is a range that reduces false detection of body movement
int delayTime = map(realtimePosition, 5, 30, 100, 600); // Map to buzz rhythm
delayTime = constrain(delayTime, 100, 600); // Keep out of range

digitalWrite(buzzerPin, HIGH);
delay(50); // 50 is the buzz duration, 100 is too long and unpleasant
digitalWrite(buzzerPin, LOW);
delay(delayTime); 

analogWrite(RED_PIN, 255); //red light on
analogWrite(BLUE_PIN, 0);
analogWrite(GREEN_PIN, 0);

} else {
digitalWrite(buzzerPin, LOW); // med realtimePostion >= standardPosition demonstrate distance is ok, then buzzer wont alert


if (realtimePosition < standardPosition - TOLERANCE){
  analogWrite(RED_PIN, 255); //red light on
  analogWrite(BLUE_PIN,0);
  analogWrite(GREEN_PIN, 0);
 } else {
  analogWrite(RED_PIN, 0); //green light on, turn green
  analogWrite(BLUE_PIN, 0);
  analogWrite(GREEN_PIN, 255);
 } 
 }
}

int getMedianDistance() {
  samples.clear();
  for (int i = 0; i < 5; i++) {  //measure 5 times rather than one time -- more stable and accurate
    samples.add(sonar.ping_cm());
    delay(30);
  }
  return samples.getMedian();
}
