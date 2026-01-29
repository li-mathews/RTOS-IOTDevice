#include "iotHeaders.hpp"

const char* password = "04xjji7sa764i"; // password for Wi-Fi network
const char* ssid = "iPhone"; // name of Wi-Fi network

int status = WL_IDLE_STATUS; // used to check status of Wi-Fi connection

const long gmtOffset_sec = -28800; // value sent to NTP server for specifying offset from UTC time
const int daylightOffset_sec = 3600; // specify target time zone uses Daylight Savings for NTP
const char* ntpServer = "pool.ntp.org"; // target server we will get time from

String authCode;
HTTPClient client;
JsonDocument commandArray;

iotData *dataController = new iotData();

iotData::iotData(){
  temperature = 0.0;
  humidity = 0.0;
  lumens = 0.0;

  checkFreq = 5;
  sendFreq = 5;  

}

void iotData::setFloatValue(int i, float j){
  switch(i){
    case 0:
      temperature = j;
      break;
    case 1:
      humidity = j;
      break;
    case 2:
      lumens = j;
      break;
    default:
      Serial.println("Invalid index in setFloatValue method.\n");
  }
}

void iotData::setFreqValue(int i, int j){
  switch(i){
    case 0:
      checkFreq = j;
      break;
    case 1:
      sendFreq = j;
      break;
    default:
      Serial.println("Invalid index in setFreqValue method.\n");
  }
}

float iotData::getFloatValue(int i){
  switch(i){
    case 0:
      return temperature;
      break;
    case 1:
      return humidity;
      break;
    case 2:
      return lumens;
      break;
    default:
      Serial.println("Error, getFloatValue entry was invalid.\n");
      return -1;
  }
}

int iotData::getFreqValue(int i){
  switch(i){
    case 0:
      return checkFreq;
    break;
    case 1:
      return sendFreq;
    break;
    default: 
      Serial.println("Error, getFreqValue entry was invaild, reverting to default Freq\n");
      return 5;
  }
}

void iotData::setCommands(){

  // change client target to QueryServerForCommands
  serverCommands.clear();
  client.begin("http://ec2-34-215-160-110.us-west-2.compute.amazonaws.com/IOTAPI/QueryServerForCommands");
  client.addHeader("Content-Type", "application/json");

  String formatJSON;
  String deserialResponse;
  bool emptyString;

  JsonDocument iotQuery;
  iotQuery["auth_code"] = authCode; // create auth_code entry, add authCode
  serializeJson(iotQuery, formatJSON); // serialize command
  Serial.println(formatJSON); // verify formatting  
  int responseCode = client.POST(formatJSON); // post request to server

  // block of code above can be isolated to single function? maybe later

  // get payload from response to client request, place in string  
  String receiveJSON = client.getString();
  //JsonDocument commandArray;

  printf("Serialized response: %s\n", receiveJSON);
  printf("Here is the Query response code: %d\n", responseCode);

  client.end();  

  if(responseCode > 0){
    printf("Here is the response code from queryCommands: %d\n", responseCode);
    deserializeJson(commandArray, receiveJSON);
    //JsonArray getCommands = commandArray["commands"];
    serverCommands = commandArray["commands"].as<JsonArray>();
    Serial.println("Getting array size: ");
    Serial.println(serverCommands.size());
    Serial.println(" end of line\n");
  }else{
    printf("setCommands method received %d from POST Request\n", responseCode);
  }

  if(serverCommands == NULL){
    printf("About to deserialize some JSON, I sure hope I don't run into some Guru Meditation error...\n");
  }
}

JsonArray iotData::getCommands(){
  printf("getCommands function is about to return serverCommands data member\n");
  if(serverCommands.isNull()){
    printf("getCommands is NULL");
  }
  return serverCommands;
}

void startWiFi(){

  WiFi.disconnect(true); // disconnect from any previous Wi-Fi networks
  delay(1000);
  WiFi.config(INADDR_NONE, INADDR_NONE, INADDR_NONE); // clear IP configuration settings
  delay(1000);
  WiFi.setHostname("HotspotESP32"); // set a host name for the ESP32
  delay(1000);
  WiFi.mode(WIFI_STA); // set mode of Wi-Fi to Station, connect to a pre-existing network
  delay(1000);

  WiFi.begin(ssid, password); // connect to specified network and enter password
  delay(1000);
  status = WiFi.status(); // get current status of Wi-Fi connection

  while(status != WL_CONNECTED){
    printf("Connecting...\n");
    status = WiFi.begin(ssid, password);
    delay(1000);
  }

  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer); 
  //printf("Made it past configTime\n"); 
}

void getTime(){
  
  //Serial.print("Entered getTime Function\n");
  struct tm ntptime;

  if(!getLocalTime(&ntptime)){
    Serial.print("Could not get time\n");
  }
  Serial.print(&ntptime, "%A, %B %d %Y %H:%M:%S");
  Serial.print("\n");

  strftime(returnString, sizeof(returnString), "%B %d %Y", &ntptime);
  strftime(otherReturnString, sizeof(returnString), "%H:%M:%S", &ntptime);

}

void getAuthCode(){
  // start the HTTP client, target Register URL
  client.begin("http://ec2-34-215-160-110.us-west-2.compute.amazonaws.com/IOTAPI/RegisterWithServer");
  
  // generate JSON request using JSON Document
  // specifying two entries, the key and my IOT ID
  JsonDocument doc;
  doc["key"] = "2436e8c114aa64ee";
  doc["iotid"] = "1013";

  // serialize JSON into a string
  String formatJSON;
  serializeJson(doc, formatJSON);
  
  // print string value to verify 
  //Serial.print(formatJSON);
  //Serial.print("\n");

  // specify Content Type of HTTP client
  client.addHeader("Content-Type", "application/json");

  // post the HTTP request with JSON string as a payload, get response Code
  int responseCode = client.POST(formatJSON);
  
  // get payload from response to client request, place in string  
  String receiveJSON = client.getString();

  // create a new JSON document to deserialize payload
  JsonDocument deserialJSON;

  // check for HTTPClient library errors in 
  // response code
  if(responseCode > 0){
    Serial.println(responseCode); // verify responseCode
    deserializeJson(deserialJSON, receiveJSON); // deserialize JSON payload to document
    String deserialResponse = deserialJSON["auth_code"]; // get string value from auth_code entry
    authCode = deserialResponse;
    Serial.println(deserialResponse); // print to get value of auth_code
  }else{
    Serial.println("Something went wrong\n"); // indicate error
  }

  client.end(); // end current request to server
}

void sendData(){
  client.begin("http://ec2-34-215-160-110.us-west-2.compute.amazonaws.com/IOTAPI/IOTData");
  client.addHeader("Content-Type", "application/json");

  String formatJSON;
  String deserialResponse;
  bool emptyString;

  JsonDocument iotQuery;
  iotQuery["auth_code"] = authCode; // create auth_code entry, add authCode
  iotQuery["temperature"] = 1.234;
  iotQuery["humidity"] = 5.678;
  iotQuery["light"] = 9.0123;
  iotQuery["latitude"] = 4.567;
  iotQuery["longitude"] = 8.901;
  iotQuery["altitude"] = 2.345;
  iotQuery["time"] = "1999-12-31 00:00:01";
  serializeJson(iotQuery, formatJSON); // serialize command
  Serial.println(formatJSON); // verify formatting  
  int responseCode = client.POST(formatJSON); // post request to server

  // block of code above can be isolated to single function? maybe later

  // get payload from response to client request, place in string  
  String receiveJSON = client.getString();
  //JsonDocument commandArray;

  printf("Serialized response: %s\n", receiveJSON);
  printf("Here is the Query response code: %d\n", responseCode);

  client.end();
}