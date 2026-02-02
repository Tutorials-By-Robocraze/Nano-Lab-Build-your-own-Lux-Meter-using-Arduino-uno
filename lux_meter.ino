#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <BH1750.h>

// OLED display dimensions
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Create an SSD1306 OLED display object (I2C)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Create a BH1750 sensor object
BH1750 lightMeter;

void setup() {
// Initialize serial communication for debugging
Serial.begin(9600);

// Initialize the OLED display
if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // Address 0x3C for 128x64
Serial.println(F("SSD1306 allocation failed"));
for (;;);
}

// Clear the display buffer
display.clearDisplay();

// Initialize the BH1750 sensor
if (!lightMeter.begin()) {
Serial.println(F("Error initializing BH1750 sensor!"));
for (;;);
}

Serial.println(F("BH1750 Test begins"));

// Setup the display text properties
display.setTextSize(1);
display.setTextColor(WHITE);
display.setCursor(0, 0);
display.display();
}

void loop() {
// Read light intensity in lux from the BH1750 sensor
float lux = lightMeter.readLightLevel();

// Print the lux value to the Serial Monitor
Serial.print("Light Intensity: ");
Serial.print(lux);
Serial.println(" lux");

// Display the lux value on OLED
display.clearDisplay();
display.setCursor(0, 0);
display.setTextSize(2);
display.print("Light: ");
display.setCursor(0, 30);
display.print(lux);
display.print(" lx");

display.display(); // Update the OLED display

delay(1000); // Update every 1 second
}