#include <SPI.h>
#include <LiquidCrystal.h>

const int DISPLAY_RS_PIN = 7;
const int DISPLAY_ENABLE_PIN = 6;
const int DISPLAY_D4_PIN = 5;
const int DISPLAY_D5_PIN = 4;
const int DISPLAY_D6_PIN = 3;
const int DISPLAY_D7_PIN = 2;

const int DIGIPOT_CS_PIN = 10;

const unsigned long SPI_CLOCK_HZ = 1000000UL;
const int SPI_TRANSFER_MODE = SPI_MODE1;

const int MIN_CONTRAST = 0;
const int MAX_CONTRAST = 20;
const int CONTRAST_DELTA = 1;

const int DISPLAY_WIDTH = 16;
const int DISPLAY_HEIGHT = 2;
const int START_COLUMN = 0;
const int TOP_ROW = 0;
const int BOTTOM_ROW = 1;

const unsigned long CHANGE_PERIOD_MS = 500;

LiquidCrystal screen(
  DISPLAY_RS_PIN,
  DISPLAY_ENABLE_PIN,
  DISPLAY_D4_PIN,
  DISPLAY_D5_PIN,
  DISPLAY_D6_PIN,
  DISPLAY_D7_PIN
);

int contrastLevel = MIN_CONTRAST;
int stepSign = CONTRAST_DELTA;
unsigned long previousTickMs = 0;

void setupDigipotPin() {
  pinMode(DIGIPOT_CS_PIN, OUTPUT);
  digitalWrite(DIGIPOT_CS_PIN, HIGH);
}

void setupScreen() {
  screen.begin(DISPLAY_WIDTH, DISPLAY_HEIGHT);
  screen.clear();
  screen.setCursor(START_COLUMN, TOP_ROW);
  screen.print("SPI Lab LCD 1602");
}

bool isChangePeriodElapsed() {
  return millis() - previousTickMs >= CHANGE_PERIOD_MS;
}

void sendDigipotValue(byte level) {
  SPI.beginTransaction(SPISettings(SPI_CLOCK_HZ, MSBFIRST, SPI_TRANSFER_MODE));
  digitalWrite(DIGIPOT_CS_PIN, LOW);
  SPI.transfer(level);
  digitalWrite(DIGIPOT_CS_PIN, HIGH);
  SPI.endTransaction();
}

void displayContrastLevel(byte level) {
  screen.setCursor(START_COLUMN, BOTTOM_ROW);
  screen.print("Contrast: ");
  screen.print(level);
  screen.print("   ");
}

void advanceContrastLevel() {
  contrastLevel += stepSign;

  if (contrastLevel >= MAX_CONTRAST) {
    contrastLevel = MAX_CONTRAST;
    stepSign = -CONTRAST_DELTA;
  } else if (contrastLevel <= MIN_CONTRAST) {
    contrastLevel = MIN_CONTRAST;
    stepSign = CONTRAST_DELTA;
  }
}

void setup() {
  setupDigipotPin();
  SPI.begin();
  setupScreen();

  sendDigipotValue(contrastLevel);
  displayContrastLevel(contrastLevel);
  previousTickMs = millis();
}

void loop() {
  if (!isChangePeriodElapsed()) {
    return;
  }

  previousTickMs = millis();
  advanceContrastLevel();
  sendDigipotValue(contrastLevel);
  displayContrastLevel(contrastLevel);
}