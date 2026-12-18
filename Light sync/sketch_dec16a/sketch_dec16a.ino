#include <Adafruit_NeoPixel.h> 

#define LED_PIN 14 
#define NUM_LEDS 8 

String r;
String b;
String g;
String n;
int finalr;
int finalb;
int finalg;
int finaln;

Adafruit_NeoPixel strip = Adafruit_NeoPixel(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800); 

void setup() {
  Serial.begin(115200);
  strip.begin(); 
  strip.show();
}

void loop() {
  if (!Serial.available()) {
    return;
  }

  String line = Serial.readStringUntil('\n');
  line.trim();
  if (line.length() == 0) {
    return;
  }

  int firstComma = line.indexOf(',');
  int secondComma = line.indexOf(',', firstComma + 1);
  int thirdComma = line.indexOf(',', secondComma + 1);

  if (firstComma != -1 && secondComma != -1 && thirdComma != -1) {
    r = line.substring(0, firstComma);
    g = line.substring(firstComma + 1, secondComma);
    b = line.substring(secondComma + 1, thirdComma);
    n = line.substring(thirdComma + 1);

    r.trim();
    g.trim();
    b.trim();
    n.trim();

    finalr = r.toInt();
    finalg = g.toInt();
    finalb = b.toInt();
    finaln = n.toInt();

    if (finaln >= 0 && finaln < NUM_LEDS) {
      strip.setPixelColor(finaln, strip.Color(finalr, finalg, finalb));
      strip.show();
    }
  }
}