// defines pins numbers
#include <Servo.h>

#include <NewPing.h>
//Inside

#include <SoftwareSerial.h>
SoftwareSerial mySerial(9, 10);
char msg;
char call;

Servo myservo;




const int trigPin = 6;
const int echoPin = 5;


NewPing sonar(trigPin, echoPin, 200); 


int posout = 0; 


// defines variables

void setup() {


mySerial.begin(9600);   // Setting the baud rate of GSM Module  
  Serial.begin(9600);    // Setting the baud rate of Serial Monitor (Arduino)
  Serial.println("GSM SIM900A BEGIN");
  Serial.println("Enter character for control option:");
  Serial.println("h : to disconnect a call");
  Serial.println("i : to receive a call");
  Serial.println("s : to send message");
  Serial.println("c : to make a call");  
  Serial.println("e : to redial");
  Serial.println();
  delay(100);
   
pinMode(trigPin, OUTPUT); // Sets the trigPin as an Output
pinMode(echoPin, INPUT); // Sets the echoPin as an Input


Serial.begin(9600); // Starts the serial communication
}
void loop() {

float distance=sonar.ping_in();



Serial.print("distanceIn:");
Serial.println(distance);

delay(1000);
if(distance<4)
{
 
      SendMessage();
  

  
}
else
{
   digitalWrite(8,LOW);
}

}


void SendMessage()
{
  mySerial.println("AT+CMGF=1");    //Sets the GSM Module in Text Mode
  delay(1000);  // Delay of 1000 milli seconds or 1 second
  mySerial.println("AT+CMGS=\"+9779867161709\"\r"); // Replace x with mobile number
  delay(1000);
  mySerial.println("Dustbin is full Please Empty it");// The SMS text you want to send
  delay(100);
   mySerial.println((char)26);// ASCII code of CTRL+Z
  delay(1000);
}
