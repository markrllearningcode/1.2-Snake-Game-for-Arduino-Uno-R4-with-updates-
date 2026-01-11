#include "Arduino_LED_Matrix.h"

ArduinoLEDMatrix matrix;
byte frame [8][12];
byte flatFrame [8 * 12];

struct Point {
  byte x;
  byte y;
};

Point snake[100];
int snakeLength = 3;
Point food;
int direction = 0;

enum GameState { START_SCREEN, PLAYING, GAME_OVER};
GameState state = START_SCREEN;

int score = 0;

void setup() {
  pinMode(A0, INPUT);
  pinMode(A1, INPUT);

  matrix.begin();

  resetGame();
  state = START_SCREEN;
}

void loop() {

  if (state == START_SCREEN) {
    drawStartScreen();

    if (joystickMoved()) {
      resetGame();
      state = PLAYING;
      delay(200);
    }
    return;
  }

  if (state == GAME_OVER) {
    drawGameOverScreen();

    if (joystickMoved()) {
      resetGame();
      state = PLAYING;
      delay(200);
    }
    return;
  }

  int x = analogRead(A0);
  int y = analogRead(A1);


  if (x > 600 && direction != 3) direction = 1;
  else if (x < 400 && direction != 1) direction = 3;
  else if (y > 600 && direction != 0) direction = 2;
  else if (y < 400 && direction != 2) direction = 0;

  moveSnake();

  if (snake [0].x == food.x && snake[0].y == food.y) {
    snake[snakeLength] = snake[snakeLength - 1];
    if (snakeLength < 100) snakeLength++;
    score++;
    generateFood();
  }

  for (int i = 1; i < snakeLength; i++) {
    if (snake[0].x == snake[i].x && snake[0].y == snake[i].y) {
      state = GAME_OVER;
      return;
    }
  }

  drawFrame ();

  delay(200);
}

void resetGame() {

  snakeLength = 3;
  snake[0] = { 6, 4 };
  snake[1] = { 6, 5 };
  snake[2] = { 6, 6 };
  direction = 0;
  score = 0;
  generateFood();
}

void clearFrame() {
  for (int y = 0; y < 8; y++) {
    for (int x = 0; x < 12; x++) {
      frame[y][x] = 0;
    }
  }
}

void showFrame() {
  int idx = 0;
  for (int y = 0; y < 8; y++) {
    for (int x = 0; x < 12; x++) { 
      flatFrame[idx++] = frame[y][x] ? 255 : 0;
    }
  }
  matrix.loadPixels(flatFrame, 8 * 12);
}

void drawStartScreen() {
  clearFrame();

  for (int x = 0; x < 12; x++) { frame[0][x] = 1; frame[7][x] = 1; }
  for (int y = 0; y < 8; y++) { frame[y][0] = 1; frame[y][11] = 1; }

  if((millis() / 300) % 2 == 0) frame[3][5] = 1;

  showFrame();
}

void drawGameOverScreen() {
  clearFrame();

  for (int i = 0; i < 8; i++) {
    int x1 = (i * 11) / 7;
    int x2 = 11 - x1;
    frame[i][x1] = 1;
    frame[i][x2] = 1;
  }

  if((millis() / 250) % 2 == 1) clearFrame();

  showFrame();
}

bool joystickMoved() {
  int x = analogRead(A0);
  int y = analogRead(A1);
  return (x > 650 || x < 350 || y > 650 || y < 350);
}

void moveSnake() {
  for (int i = snakeLength - 1; i > 0; i--) {
    snake[i] = snake[i - 1];
  }

  switch (direction) {

    case 0:
    snake[0].y = (snake[0].y - 1 + 8) % 8;
    break;

    case 1:
    snake[0].x = (snake[0].x + 1) % 12;
    break;

    case 2:
    snake[0].y = (snake[0].y + 1) % 8;
    break;

    case 3:
    snake[0].x = (snake[0].x - 1 + 12) % 12;
    break;
  }
}

void generateFood() {
  Point possibleLocations [8 * 12];
  int idx = 0;

  for (int y = 0; y < 8; y++) {
    for (int x = 0; x < 12; x++) {
      bool overlap = false;

      for (int i = 0; i < snakeLength; i++) {
        if (snake[i].x == x && snake[i].y == y) {
          overlap = true;
          break;
        }
      }
      if (!overlap) {
        possibleLocations[idx++] = { x, y };
      }
    }
  }
  int choice = random(0, idx);
  food = possibleLocations[choice];
}

void drawFrame() {

  for (int y = 0; y < 8; y++) {
    for (int x = 0; x < 12; x++) {
      frame[y][x] = 0;
    }
  }

  for (int i = 0; i < snakeLength; i++) {
    frame[snake[i].y][snake[i].x] = 1;
  }

  frame[food.y][food.x] = 1;

  int idx = 0;
  for (int y = 0; y < 8; y++) {
    for (int x = 0; x < 12; x++) {
      flatFrame[idx++] = frame[y][x];
    }
  }

  matrix.loadPixels(flatFrame, 8 * 12);
}

