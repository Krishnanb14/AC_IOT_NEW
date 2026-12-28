#include <Arduino.h>
#include<time.h>
#include <WiFi.h>
#define AC1_IN 13
#define AC2_IN 12
#define AC3_IN 14
#define AC4_IN 27
#define AC5_IN 26
#define AC6_IN 25

#define AC1_LED 33
#define AC2_LED 32
#define AC3_LED 35
#define AC4_LED 34
#define AC5_LED 22
#define AC6_LED 23

#define AC1_OUT 15
#define AC2_OUT 2
#define AC3_OUT 4
#define AC4_OUT 5
#define AC5_OUT 18
#define AC6_OUT 19
//test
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
  Serial.println("Connecting to WiFi");
  while(WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.println(".");
  }
  Serial.println("Connected to WiFi");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

void AC_Permission()
{
  getLocalTime(&timeinfo); 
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
  Cur_State=~Pre_State;
}
void isINPUT()
{
  if(digitalRead(AC1_IN)==HIGH)
  {
    if(AC_Permit)
    {
      AC_State[0]=~AC_State[0];
    }
    else if(AC_Ext)
    {
      AC_ON_TIME[0]=millis();
      AC_Ext_State[0]=1;
    }
    Cur_State=~Pre_State;
  }
  if(digitalRead(AC2_IN)==HIGH)
  {
    if(AC_Permit)
    {
      AC_State[1]=~AC_State[1];
    }
    else if(AC_Ext)
    {
      AC_ON_TIME[1]=millis();
      AC_Ext_State[1]=1;
    }
    Cur_State=~Pre_State;
  }
  if(digitalRead(AC3_IN)==HIGH)
  {
    if(AC_Permit)
    {
      AC_State[2]=~AC_State[2];
    }
    else if(AC_Ext)
    {
      AC_ON_TIME[2]=millis();
      AC_Ext_State[2]=1;
    }
    Cur_State=~Pre_State;
  }
  if(digitalRead(AC4_IN)==HIGH)
  {
    if(AC_Permit)
    {
      AC_State[3]=~AC_State[3];
    }
    else if(AC_Ext)
    {
      AC_ON_TIME[3]=millis();
      AC_Ext_State[3]=1;
    }
    Cur_State=~Pre_State;
  }
  if(digitalRead(AC5_IN)==HIGH)
  {
    if(AC_Permit)
    {
      AC_State[4]=~AC_State[4];
    }
    else if(AC_Ext)
    {
      AC_ON_TIME[4]=millis();
      AC_Ext_State[4]=1;
    }
    Cur_State=~Pre_State;
  }
  if(digitalRead(AC6_IN)==HIGH)
  {
    if(AC_Permit)
    {
      AC_State[5]=~AC_State[5];
    }
    else if(AC_Ext)
    {
      AC_ON_TIME[5]=millis();
      AC_Ext_State[5]=1;
    }
    Cur_State=~Pre_State;
  }
}
void Relay_Change()
{
  if(AC_State[0]==1||AC_Ext_State[0]==1)
  {
    digitalWrite(AC1_OUT, HIGH);
    digitalWrite(AC1_LED, HIGH);
  }
  else
  {
    digitalWrite(AC1_OUT, LOW);
    digitalWrite(AC1_LED, LOW);
  }
  if(AC_State[1]==1||AC_Ext_State[1]==1)
  {
    digitalWrite(AC2_OUT, HIGH);
    digitalWrite(AC2_LED, HIGH);
  }
  else
  {
    digitalWrite(AC2_OUT, LOW);
    digitalWrite(AC2_LED, LOW);
  }
  if(AC_State[2]==1||AC_Ext_State[2]==1)
  {
    digitalWrite(AC3_OUT, HIGH);
    digitalWrite(AC3_LED, HIGH);
  }
  else
  {
    digitalWrite(AC3_OUT, LOW);
    digitalWrite(AC3_LED, LOW);
  }
  if(AC_State[3]==1||AC_Ext_State[3]==1)
  {
    digitalWrite(AC4_OUT, HIGH);
    digitalWrite(AC4_LED, HIGH);
  }
  else
  {
    digitalWrite(AC4_OUT, LOW);
    digitalWrite(AC4_LED, LOW);
  }
  if(AC_State[4]==1||AC_Ext_State[4]==1)
  {
    digitalWrite(AC5_OUT, HIGH);
    digitalWrite(AC5_LED, HIGH);
  }
  else
  {
    digitalWrite(AC5_OUT, LOW);
    digitalWrite(AC5_LED, LOW);
  }
  if(AC_State[5]==1||AC_Ext_State[5]==1)
  {
    digitalWrite(AC6_OUT, HIGH);
    digitalWrite(AC6_LED, HIGH);
  }
  else
  {
    digitalWrite(AC6_OUT, LOW);
    digitalWrite(AC6_LED, LOW);
  }
}
void setup() 
{
  Serial.begin(115200);
  pinMode(AC1_IN, INPUT_PULLDOWN);
  pinMode(AC2_IN, INPUT_PULLDOWN);
  pinMode(AC3_IN, INPUT_PULLDOWN);
  pinMode(AC4_IN, INPUT_PULLDOWN);
  pinMode(AC5_IN, INPUT_PULLDOWN);
  pinMode(AC6_IN, INPUT_PULLDOWN);
  pinMode(AC1_LED, OUTPUT);
  pinMode(AC2_LED, OUTPUT);
  pinMode(AC3_LED, OUTPUT);
  pinMode(AC4_LED, OUTPUT);
  pinMode(AC5_LED, OUTPUT);
  pinMode(AC6_LED, OUTPUT);
  pinMode(AC1_OUT, OUTPUT);
  pinMode(AC2_OUT, OUTPUT); 
  pinMode(AC3_OUT, OUTPUT);
  pinMode(AC4_OUT, OUTPUT);
  pinMode(AC5_OUT, OUTPUT);
  pinMode(AC6_OUT, OUTPUT);
  WiFi_init();
  configTime(19800, 0, "pool.ntp.org");
  PreviousMillis=millis();
  getLocalTime(&timeinfo);
}

void loop() 
{
  if (!getLocalTime(&timeinfo))
    return;
  while(WiFi.status() != WL_CONNECTED)
    WiFi_init();
  if(millis()-PreviousMillis>=86400)
  {
    configTime(19800, 0, "pool.ntp.org");
    PreviousMillis=millis();
  }
  AC_Permission();
  if(!AC_Permit)
  Relay_OFF();
  isINPUT();
  if(AC_Ext)
  {
    for(uint8_t i=0;i<6;i++)
    {
      if((AC_Ext_State[i]==1)&&(millis()-AC_ON_TIME[i]>=7200))
      {
        AC_Ext_State[i]=0;
        Cur_State=~Pre_State;
      }  
    }
  }
  if(Pre_State!=Cur_State)
  {
    Relay_Change();
    Cur_State=Pre_State;
  }
}
