#include <Arduino.h>
#include<time.h>
#include <WiFi.h>
#include <WebServer.h>

WebServer server(80);
uint8_t AC_IN[6] = {33,32,35,34,39,36};
uint8_t AC_LED[6] = {13,14,26,25,4,16};
uint8_t AC_OUT[6]={17,18,19,21,22,23};
const char* AC_Name[6] = {"AC1","AC2","AC3","AC4","AC5","AC6"
};

bool AC_State[6]={0}; 
bool AC_Ext_State[6]={0};
unsigned long AC_ON_TIME[6]={0};
bool AC_Ext=0;
bool AC_Permit=0;
bool Pre_State=0;
bool Cur_State=0;

char const *ssid = "MaestroSF";
char const *password = "MwbscAP@2027";
struct tm timeinfo;
unsigned long PreviousMillis=0;

void WiFi_init()
{
  WiFi.begin(ssid, password);
  delay(10000);
  Serial.println("Connecting to WiFi");
  while(WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.println(".");
  }
  Serial.println("Connected to WiFi");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>AC Controller IOT</title>
<style>
body {
  font-family: Arial, sans-serif;
  background: #f4f4f4;
  margin: 0;
  padding: 20px;
}
.container {
  max-width: 450px;
  margin: 30px auto;
  background: white;
  padding: 25px;
  border-radius: 12px;
}
h2 {
  margin-top: 0;
  text-align: center;
}
.ac-row {
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding: 18px 5px;
  border-bottom: 1px solid #eee;
}
.ac-row:last-child {
  border-bottom: none;
}
.switch {
  position: relative;
  width: 52px;
  height: 28px;
  background: #ccc;
  border-radius: 20px;
  cursor: pointer;
  transition: 0.2s;
}
.switch::before {
  content: "";
  position: absolute;
  width: 22px;
  height: 22px;
  background: white;
  border-radius: 50%;
  top: 3px;
  left: 3px;
  transition: 0.2s;
}
.switch.on {
  background: #16a34a;
}
.switch.on::before {
  transform: translateX(24px);
}
</style>
</head>
<body>
<div class="container">
<h2>AC Controller IOT</h2>
<div id="ac-list"></div>
</div>
<script>
async function updateStatus() {
  try {
    const response = await fetch('/status');
    if (!response.ok) throw new Error();
    const data = await response.json();
    document.getElementById('ac-list').innerHTML =
      data.map((item, index) => `
        <div class="ac-row">
          <strong>${item.name}</strong>
          <div class="switch ${item.state ? 'on' : ''}"
            onclick="toggleAC(${index})">
          </div>
        </div>
      `).join('');
  }
  catch(error) {
    console.log('Connection error');
  }
}
async function toggleAC(id) {
  try {
    await fetch('/toggle?id=' + id, {
      method: 'POST'
    });
    updateStatus();
  }
  catch(error) {
    console.log('Toggle failed');
  }
}
updateStatus();
setInterval(updateStatus, 500);
</script>
</body>
</html>
)rawliteral";

void handleStatus() 
{
  String json = "[";
  for (uint8_t i = 0; i < 6; i++) 
  {
    json += "{";
    json += "\"name\":\"";
    json += AC_Name[i];
    json += "\",";
    json += "\"state\":";
    json += (AC_State[i] == 1) ? "true" : "false";
    json += "}";
    if (i < 5) json += ",";
  }
  json += "]";
  server.send(200, "application/json", json);
}

void handleToggle() 
{
  if (!server.hasArg("id")) 
  {
    server.send(400, "text/plain", "Missing ID");
    return;
  }
  String value = server.arg("id");
  if (value.length() != 1 ||value[0] < '0' || value[0] > '5') 
  {
    server.send(400, "text/plain", "Invalid ID");
    return;
  }
  uint8_t id = value.toInt();
  AC_State[id] = !AC_State[id];
  Cur_State = !Pre_State;
  server.send(200, "text/plain", "OK");
}

void setupWebPage() 
{
  server.on("/", HTTP_GET, []() {server.send_P(200, "text/html", webpage);});
  server.on("/status", HTTP_GET, handleStatus);
  server.on("/toggle", HTTP_POST, handleToggle);
  server.begin();
}

void AC_Permission()
{
  getLocalTime(&timeinfo); 
  Serial.print("Current Time: ");
  Serial.print(timeinfo.tm_hour);
  Serial.print(":");
  Serial.println(timeinfo.tm_min);
  if((timeinfo.tm_hour == 11 && timeinfo.tm_min >= 0 && timeinfo.tm_min <= 15)||
  (timeinfo.tm_hour == 13) ||
  (timeinfo.tm_hour == 16 && timeinfo.tm_min >= 0 && timeinfo.tm_min <= 15)||
  (timeinfo.tm_hour >= 18 && timeinfo.tm_min >= 30)||
  (timeinfo.tm_hour < 9))
  AC_Permit=0;
  else
  AC_Permit=1;
  if(((timeinfo.tm_hour >= 18 && timeinfo.tm_min >= 30)||(timeinfo.tm_hour < 9))&&(!AC_Permit))
  AC_Ext=1;
  else
  AC_Ext=0;
}

void Relay_OFF()
{
  for(uint8_t i=0;i<6;i++)
    AC_State[i]=0;
  Cur_State=!Pre_State;
}

void isINPUT()
{
  for(uint8_t i=0;i<6;i++)
  {
    if(digitalRead(AC_IN[i])==HIGH)
    {
      if(AC_Permit)
      {
        AC_State[i]=!AC_State[i];
        Cur_State=!Pre_State;
      }
      else if(AC_Ext)
      {
        AC_ON_TIME[i]=millis();
        AC_Ext_State[i]=!AC_Ext_State[i];
        Cur_State=!Pre_State;
      }
    }
  }
}

void Relay_Change()
{
  for(uint8_t i=0;i<6;i++)
  {
    if(AC_State[i]==1||AC_Ext_State[i]==1)
    {
      digitalWrite(AC_OUT[i], HIGH);
      digitalWrite(AC_LED[i], HIGH);
    }
    else
    {
      digitalWrite(AC_OUT[i], LOW);
      digitalWrite(AC_LED[i], LOW);
    }
  }
}

void setup() 
{
  Serial.begin(115200);
  for(uint8_t i=0;i<6;i++)
  {
    pinMode(AC_IN[i],INPUT);
    pinMode(AC_LED[i],OUTPUT);
    pinMode(AC_OUT[i],OUTPUT);
  }
  WiFi_init();
  setupWebPage();
  configTime(19800, 0, "pool.ntp.org");
  PreviousMillis=millis();
  getLocalTime(&timeinfo);
}

void loop() 
{
  if(!getLocalTime(&timeinfo))
  {
    Serial.println("Time not available");
    delay(1000);
    return;
  }
  while(WiFi.status() != WL_CONNECTED)
    WiFi_init();
  if(millis()-PreviousMillis>=86400000UL)
  {
    configTime(19800, 0, "pool.ntp.org");
    PreviousMillis=millis();
  }
  AC_Permission();
  if(!AC_Permit)
  Relay_OFF();
  if(AC_Permit||AC_Ext)
  isINPUT();
  if(AC_Ext)
  {
    for(uint8_t i=0;i<6;i++)
    {
      if((AC_Ext_State[i]==1)&&(millis()-AC_ON_TIME[i]>=7200000UL))
      {
        AC_Ext_State[i]=0;
        Cur_State=!Pre_State;
      }  
    }
  }
  server.handleClient();
  if(Pre_State!=Cur_State)
  {
    Relay_Change();
    Cur_State=Pre_State;
  }
}