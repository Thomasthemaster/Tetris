/*
Tetris Game
Made by Thomas Hung
Dec 5, 2026

Uses 4 MAX7219 LED Matrices stacked vertically on top of each other to make a replica of the game Tetris.
*/

#include <LiquidCrystal_I2C.h>
#include <LedControl.h>
#include <EEPROM.h>

// OBJECTS
LedControl matrix = LedControl(11, 13, 5, 4);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// BOARD & LOGIC
int highScore = 0;
bool board[24][8] = { 0 };
bool frame[24][8] = { 0 };
unsigned long previousFall = 0;
int fallInterval = 250;
int moveInterval = 50;
bool isGameOver = false;
int score = 0;
String music = "on";
bool piece[4][4] = {
  { 1, 1, 0, 0 },
  { 1, 1, 0, 0 },
  { 0, 0, 0, 0 },
  { 0, 0, 0, 0 }
};
int pieceX = 2;
int pieceY = 0;
int currentPiece;
int nextPiece;
int xVal;
int yVal;
int swVal;
int buttonVal;

// PINS & OTHER
const int buttonPin = A3;
const int mutePin = A2;
int muteVal;
int oldMuteVal = 1;
const int xPin = A6;
const int yPin = A7;
const int swPin = 2;
const int buzzPin = A0;
const int unusedPin = A1;  // for random seeding

int smallDelay = 3;
int delayTime = 150;
int delayTime2 = 2500;

int matrixBrightness = 5;

// Music
int melody[] = {
  523, 659, 784, 659,
  587, 698, 880, 698,
  523, 659, 784, 1047,
  880, 784, 659, 523
};

int musicIndex = 0;
unsigned long previousNote = 0;
int noteDuration = 140;

void updateMusic() {
  if (millis() - previousNote >= noteDuration + 30) {
    previousNote = millis();

    tone(buzzPin, melody[musicIndex], noteDuration);

    musicIndex++;

    if (musicIndex >= 16) {
      musicIndex = 0;
    }
  }
}

void updateLCD() {
  lcd.clear();
  lcd.print("Score: ");
  lcd.print(score);
  lcd.setCursor(0, 1);
  lcd.print("Best: ");
  lcd.print(highScore);
}

void resetGame() {
  for (int y = 0; y < 24; y++) {
    for (int x = 0; x < 8; x++) {
      board[y][x] = false;
    }
  }
  score = 0;
  updateLCD();
  isGameOver = false;

  currentPiece = random(0, 7);
  generateNextPiece();
  drawNextPiece();
  loadPiece(currentPiece);

  pieceX = 3;
  pieceY = 0;

  previousFall = millis();

  renderGame();
  noTone(buzzPin);
}

void rotatePiece() {
  bool rotated[4][4] = {0};
  bool original[4][4];
  for (int y = 0; y < 4; y++) {
    for (int x = 0; x < 4; x++) {
      original[y][x] = piece[y][x];
    }
  }
  for (int y = 0; y < 4; y++) {
    for (int x = 0; x < 4; x++) {
      rotated[x][3-y] = piece[y][x];
    }
  }
  for (int y = 0; y < 4; y++) {
    for (int x = 0; x < 4; x++) {
      piece[y][x] = rotated[y][x];
    }
  }
  if (!canMove(0, 0)) {
    for (int y = 0; y < 4; y++) {
      for (int x = 0; x < 4; x++) {
        piece[y][x] = original[y][x];
      }
    }
  }
}

void movePiece() {
  checkControls();
  if (yVal < 123) {
    if (canMove(-1, 0)) {
      pieceX--;
    }
    else {
      return;
    }
  }
  if (yVal > 900) {
    if (canMove(1, 0)) {
      pieceX++;
    }
    else {
      return;
    }
  }
  if (xVal > 900) {
    rotatePiece();
    delay(delayTime);
  }
  while (swVal == 0) {
    if (canMove(0, 1)) {
      pieceY++;
      delay(smallDelay);
      renderGame();
    }
    else {
      break;
    }  
    checkControls();
  }
  renderGame();
  delay(moveInterval);
}

int getDevice(int y) {
  int device = 2 - (y / 8);
  return device;
}

int getLocalRow(int y) {
  int row = y % 8;
  return row;
}

void drawPixel(int x, int y, bool state) {
  int device = getDevice(y);
  int row = 7 - x;
  int col = getLocalRow(y);

  matrix.setLed(device, row, col, state);
}

void buildFrame() {
  for (int y = 0; y < 24; y++) {
    for (int x = 0; x < 8; x++) {
      frame[y][x] = board[y][x];
    }
  }
  for (int y = 0; y < 4; y++) {
    for (int x = 0; x < 4; x++) {
      if (piece[y][x] == 1) {
        frame[pieceY + y][pieceX + x] = 1;
      }
    }
  }
}

void drawBoard() {
  for (int y = 0; y < 24; y++) {
    for (int x = 0; x < 8; x++) {
      drawPixel(x, y, board[y][x]);
    }
  }
}

void gameOver() {
  isGameOver = true;

  // Losing sound effect
  tone(buzzPin, 400, 300);
  delay(350);
  tone(buzzPin, 250, 500);
  delay(550);
  noTone(buzzPin);

  // Display final score
  lcd.clear();
  lcd.setCursor(3, 0);
  lcd.print("GAME OVER");
  lcd.setCursor(0, 1);
  lcd.print("Score: ");
  lcd.print(score);
  delay(delayTime2);
  lcd.setCursor(0, 0);
  updateLCD();

  // Turn on every LED
  for (int d = 0; d < 4; d++) {
    for (int row = 0; row < 8; row++) {
      matrix.setRow(d, row, B11111111);
    }
  }

  // Wait for button press
  while (digitalRead(buttonPin) == HIGH) {
    // Wait here until the button is pressed
  }

  delay(50); // Basic button debounce

  // Wait for button release
  while (digitalRead(buttonPin) == LOW) {
  }

  resetGame();
}

void drawPiece() {
  for (int y = 0; y < 4; y++) {
    for (int x = 0; x < 4; x++) {
      if (piece[y][x] == true) {
        drawPixel(pieceX + x, pieceY + y, true);
      }
    }
  }
}

void drawNextPiece() {
  bool original[4][4];
  matrix.clearDisplay(3);
  for (int y = 0; y < 4; y++) {
    for (int x = 0; x < 4; x++) {
      original[y][x] = piece[y][x];
    }
  }
  loadPiece(nextPiece);
  for (int y = 0; y < 4; y++) {
    for (int x = 0; x < 4; x++) {
      if (piece[y][x] == true) {
        matrix.setLed(3, y + 2, x + 2, true);
      }
    }
  }
  for (int y = 0; y < 4; y++) {
    for (int x = 0; x < 4; x++) {
      piece[y][x] = original[y][x];
    }
  }
}

void checkControls() {
  xVal = analogRead(xPin);
  yVal = analogRead(yPin);
  swVal = digitalRead(swPin);
  buttonVal = digitalRead(buttonPin);
}

void loadPiece(int id) {
  for (int y = 0; y < 4; y++) {
    for (int x = 0; x < 4; x++) {
      piece[y][x] = false;
    }
  }
  if (id == 0) { // i shape
    piece[1][0] = true;
    piece[1][1] = true;
    piece[1][2] = true;
    piece[1][3] = true;
  }
  else if (id == 1) { // o shape
    piece[0][0] = true;
    piece[0][1] = true;
    piece[1][0] = true;
    piece[1][1] = true;
  }
  else if (id == 2) { // t shape
    piece[0][0] = true;
    piece[0][1] = true;
    piece[0][2] = true;
    piece[1][1] = true;
  }
  else if (id == 3) { // s shape
    piece[1][0] = true;
    piece[1][1] = true;
    piece[0][1] = true;
    piece[0][2] = true;
  }
  else if (id == 4) { // z shape
    piece[0][0] = true;
    piece[0][1] = true;
    piece[1][1] = true;
    piece[1][2] = true;
  }
  else if (id == 5) { // j shape
    piece[0][1] = true;
    piece[1][1] = true;
    piece[2][1] = true;
    piece[2][0] = true;
  }
  else if (id == 6) { // l shape
    piece[0][0] = true;
    piece[1][0] = true;
    piece[2][0] = true;
    piece[2][1] = true;
  }
}

void renderGame() {
  buildFrame();

  for (int y = 0; y < 24; y++) {
    for (int x = 0; x < 8; x++) {
      drawPixel(x, y, frame[y][x]);
    }
  }
}

void lockPiece() {
  for (int y = 0; y < 4; y++) {
    for (int x = 0; x < 4; x++) {
      if (piece[y][x] == true) {
        board[pieceY + y][pieceX + x] = true;
      }
    }
  }
  tone(buzzPin, 500, 80);
}

void checkLines() {
  bool lineCleared = false;
  for (int num = 0; num < 24; num++) {
    if (clearRow(num)) {
      score += 100;
      updateHighScore();
      updateLCD();
      num--;
      lineCleared = true;
    }    
  }
  if (lineCleared) {
    tone(buzzPin, 988, 80);
    delay(80);
    tone(buzzPin, 1319, 180);
    delay(180);
    noTone(buzzPin);
  }
}

bool clearRow(int y) {
  for (int x = 0; x < 8; x++) {
    if (board[y][x] == false) {
      return false;
    } 
  }
  for (int rows = y; rows > 0; rows--) {
    for (int x = 0; x < 8; x++) {
      board[rows][x] = board[rows-1][x];
    }
  }
  for (int x = 0; x < 8; x++) {
    board[0][x] = false;
  }
  return true;
}

void generateNextPiece() {
  do {
    nextPiece = random(0, 7);
  } while (nextPiece == currentPiece);
}

void spawnPiece() {
  currentPiece = nextPiece;
  generateNextPiece();
  drawNextPiece();
  loadPiece(currentPiece);

  pieceX = 3;
  pieceY = 0;
  if (!canMove(0, 0)) {
    gameOver();
  }
}

bool canMove(int offsetX, int offsetY) {
  for (int y = 0; y < 4; y++) {
    for (int x = 0; x < 4; x++) {

      if (piece[y][x] == true) {
        int newX = pieceX + x + offsetX;
        int newY = pieceY + y + offsetY;

        if (newY >= 24 || newX < 0 || newX >= 8) {
          return false;
        }

        if (board[newY][newX] == true) {
          return false;
        }
      }

    }
  }

  return true;
}

void updateHighScore() {
  if (score > highScore) {
    highScore = score;
    EEPROM.put(0, highScore);
  }
}

void checkForMusic() {
  muteVal = digitalRead(mutePin);
  if (muteVal == 0 && oldMuteVal == 1) {
    if (music == "off") {
      music = "on";
    }
    else if (music == "on") {
      music = "off";
    }
  }
  if (music == "on") {
    updateMusic();
  }
  oldMuteVal = muteVal;
}

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.clear();
  highScore = EEPROM.get(0, highScore);
  if (highScore < 0) {
    highScore = 0;
  }
  randomSeed(micros() ^ analogRead(unusedPin));
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(mutePin, INPUT_PULLUP);
  pinMode(xPin, INPUT);
  pinMode(yPin, INPUT);
  pinMode(swPin, INPUT_PULLUP);
  pinMode(buzzPin, OUTPUT);
  noTone(buzzPin);
  for (int d = 0; d < 4; d++) {
    matrix.shutdown(d, false);
    matrix.setIntensity(d, matrixBrightness);
    matrix.clearDisplay(d);
  }
  currentPiece = random(0, 7);
  generateNextPiece();
  drawNextPiece();
  loadPiece(currentPiece);
  pieceX = 3;
  pieceY = 0;
  renderGame();
  updateLCD();
}

void loop() {
  if (isGameOver) {
    return;
  }
  movePiece();
  if (millis() - previousFall >= fallInterval) {
    if (canMove(0, 1)) {
      pieceY++;
    }
    else {
      lockPiece();
      checkLines();
      spawnPiece();
    }
    previousFall = millis();
    renderGame();
  }
  checkForMusic();
}
