#include <Adafruit_NeoPixel.h>

#define LED_PIN 2 
#define LED_COUNT 7
#define BRIGHTNESS 100

Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800); //mon objet lolin truc
//alors lui il a 7 leds quon controle via pin 2, protocole grb a 800 KHZ

void setup() {
  Serial.begin(115200);
 
  strip.begin(); //init
  strip.show();//pour envoyer les donnees
  strip.setBrightness(BRIGHTNESS); //on met la brightness a 100
  

}

void loop() {
  rainbow(10);
}

void rainbow(int wait) {
  for(long firstPixelHue = 0; firstPixelHue < 65536; firstPixelHue += 256) { //on fait tt les hues du cercles en bonds de 256 pr pas etre trop lents
    for(int i = 0; i < strip.numPixels(); i++) { // wirds mais numpixels == num de leds (fro tt les leds)
      int pixelHue = firstPixelHue + (i * 65536L / strip.numPixels()); //pr avoir rainbow -> on va divise le cercle chromatique (65536) en 7 parties egales, chq LED a une couleur espacee
      strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(pixelHue)));  
      //setpixelcolor -> decide la couleur de la led i, 
      // gamma32 corrige la couleur
      // comme 65536 = hue on change en rgb via colorHSV
    }
    strip.show();
    delay(wait); //10ms
  }
}