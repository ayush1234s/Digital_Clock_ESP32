// Header file includes
#include <WiFi.h>
#include <time.h>
#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>

#include "Font_Data.h"

#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 4

#define CLK_PIN   18 // or SCK
#define DATA_PIN  23 // or MOSI
#define CS_PIN    5  // or SS

// Arbitrary output pins
MD_Parola P = MD_Parola(HARDWARE_TYPE, DATA_PIN, CLK_PIN, CS_PIN, MAX_DEVICES);

#define SPEED_TIME  75
#define PAUSE_TIME  0
#define MAX_MESG    20

/**********  User Config Setting   ******************************/
char* ssid = "Ayush";
char* password = "Oppo00315";
// calculate your timezone in seconds, 1 hour = 3600 seconds and 5.30Hrs = 19800
const int timezoneinSeconds = 19800;
/***************************************************************/

int dst = 0;
uint16_t h, m, s;
uint8_t dow;
int day;
uint8_t month;
String year;

// Global variables
char szTime[9];        // hh:mm
char szsecond[4];      // AM / PM
char szMesg[MAX_MESG+1] = "";

/*
   ===== Tiny Font for AM/PM =====
   3x5 style letters so they fit in 1 module (8 columns)
   "AM" or "PM" = 3 + 1 + 3 = 7 columns => perfect fit
*/
MD_MAX72XX::fontType_t tinyAMPM[] PROGMEM =
{
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  1, 0,         // 32 - space

  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,

  // 65 = 'A'
  3, 31, 5, 31,

  // 66-76
  0,0,0,0,0,0,0,0,0,0,0,

  // 77 = 'M'
  3, 31, 2, 31,

  // 78-79
  0,0,

  // 80 = 'P'
  3, 31, 5, 7,

  // 81 onward
  0,0,0,0,0,0,0,0,0,0,

  // Fill till 255
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
};

void getsec(char *psz)
{
  if (h >= 12)
    sprintf(psz, "PM");
  else
    sprintf(psz, "AM");
}

void getTime(char *psz, bool f = true)
{
  time_t now = time(nullptr);
  struct tm* p_tm = localtime(&now);

  h = p_tm->tm_hour;
  m = p_tm->tm_min;
  s = p_tm->tm_sec;

  int displayHour = h;

  // Convert 24-hour to 12-hour
  if (displayHour == 0)
    displayHour = 12;
  else if (displayHour > 12)
    displayHour = displayHour - 12;

  sprintf(psz, "%02d%c%02d", displayHour, (f ? ':' : ' '), m);
  Serial.println(psz);
}

void setup(void)
{
  Serial.begin(115200);
  delay(10);

  Serial.println();
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
  delay(3000);

  WiFi.mode(WIFI_STA);
  getTimentp();

  P.begin(2);
  P.setInvert(false);

  // Zone 0 = left 3 modules for TIME
  // Zone 1 = right 1 module for AM/PM
  P.setZone(0, 1, 3);
  P.setZone(1, 0, 0);

  // Time font
  P.setFont(0, numeric7Se);

  // Tiny font for AM/PM
  P.setFont(1, tinyAMPM);

  getsec(szsecond);
  getTime(szTime);

  P.displayZoneText(0, szTime, PA_CENTER, SPEED_TIME, PAUSE_TIME, PA_PRINT, PA_NO_EFFECT);
  P.displayZoneText(1, szsecond, PA_CENTER, SPEED_TIME, 0, PA_PRINT, PA_NO_EFFECT);
}

void loop(void)
{
  static uint32_t lastTime = 0;
  static bool flasher = true;

  P.displayAnimate();

  if (millis() - lastTime >= 1000)
  {
    lastTime = millis();

    getsec(szsecond);         // shows AM/PM
    getTime(szTime, flasher); // blinking colon
    flasher = !flasher;

    P.displayReset(0);
    P.displayReset(1);
  }
}

void getTimentp()
{
  configTime(timezoneinSeconds, dst, "pool.ntp.org", "time.nist.gov");

  while (!time(nullptr)) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("Time Update");
}