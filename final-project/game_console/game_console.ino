#include "Math.h"
#include "pitches.h"
#include "Grid.h"

// timer0 : Pin 5、6，delay()、millis()、micros()。
// TFT LCD 顯示器
#define TFT_CLK  13
#define TFT_MISO 7 // without use
#define TFT_MOSI 12
#define TFT_DC   10
#define TFT_RST  9
#define TFT_CS   8
// 七段顯示器
#define SVN_STROBE A0
#define SVN_CLOCK  A1
#define SVN_DATA   A2
// 蜂鳴器
#define BUZZER_PIN A3
Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_MOSI, TFT_CLK, TFT_RST, TFT_MISO);

int8_t debounceDelay = 5; // 等待按鈕穩定的迭代次數
int tftWidth = tft.width();
int tftHeight = tft.height();

/*
// Current tone playing - Buzzer
int8_t currentTone = 0;
int8_t toneDuration = 0;
unsigned long toneStartTime = 0;
// Melody and timings
int melody[] = {
  NOTE_C4, 0, NOTE_D4, 0, NOTE_E4, 0, NOTE_F4, 0, NOTE_G4, 0, NOTE_A4, 0, NOTE_B4, 0, NOTE_C5, 0
};
int8_t noteDurations[] = {
  4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4
};
int melody_size = sizeof(melody)/sizeof(int);
*/

Game games[2][2];

// function declarations
boolean Ark_checkCollision(int x1, int y1, int width1, int height1, int x2, int y2, int width2, int height2);
class Block {
public:
  int x;
  int y;
  int width;
  int height;
  int colour;
  int score;
  boolean isActive = false;

  // default constructor
  Block(){}

  Block(int xpos, int ypos, int bwidth, int bheight, int bcol, int8_t bscore){
    x = xpos;
    y = ypos;
    width = bwidth;
    height = bheight;
    colour = bcol;
    score = bscore;
    isActive = true;
    drawBlock();
  }

  void drawBlock(){
    tft.fillRect(x,y,width,height,colour);
  }

  void removeBlock(){
    tft.fillRect(x,y,width,height,ILI9341_BLACK);
    isActive = false;
  }

  boolean isHit(float x1,float y1, int w1, int h1){
    return Ark_checkCollision((int)round(x1),(int)round(y1),w1,h1,x,y,width,height);
  }
};
Block blocks[5][12];

void setup() {
  Serial.begin(9600);
  while (!Serial);
  randomSeed(millis());
  
  pinMode(SVN_DATA, OUTPUT);
  pinMode(SVN_CLOCK, OUTPUT);
  pinMode(SVN_STROBE, OUTPUT);
  digitalWrite(SVN_STROBE, HIGH);
  digitalWrite(SVN_CLOCK, HIGH);
  sendCommand(0x40);
  sendCommand(0x88);
  resetDisplay();

  pinMode(BUZZER_PIN, OUTPUT);

  pinMode(TFT_CS, OUTPUT);
  digitalWrite(TFT_CS, HIGH);
  tft.begin();

  setGame();
}

// # 七段顯示器
byte SVN_number[10] = {0b00111111, 0b00000110, 0b01011011, 0b01001111, 0b01100110, 0b01101101, 0b01111101, 0b00000111, 0b01111111, 0b01100111};
// 傳送一個 byte 的內容到七段顯示器
void sendByte(byte data) {
  for (int8_t i = 0; i < 8; i++) {
    digitalWrite(SVN_CLOCK, LOW);
    digitalWrite(SVN_DATA, (data & 1 ? HIGH : LOW));
    data >>= 1;
    digitalWrite(SVN_CLOCK, HIGH);
  }
}
// 設定 strobe 以輸入 1 個 byte 的資料
void sendCommand(byte cmd) {
  digitalWrite(SVN_STROBE, LOW);
  sendByte(cmd);
  digitalWrite(SVN_STROBE, HIGH);
}
// 從七段顯示器讀取一個 byte
byte get_byte(){
  byte data = 0x00;
  pinMode(SVN_DATA, INPUT);
  for (int8_t i = 0; i < 8; i++) {
    digitalWrite(SVN_CLOCK, LOW);
    if (digitalRead(SVN_DATA)) data |= (0x01 << i);
    digitalWrite(SVN_CLOCK, HIGH);
  }
  pinMode(SVN_DATA, OUTPUT);
  return data;
}
// 讀取按鍵狀態回傳
byte get_Button() { 
  byte keys = 0x00;
  digitalWrite(SVN_STROBE, LOW); 
  sendByte(0x42);
  for(int8_t i = 0; i < 4; i++) {
    byte temp = get_byte(); 
    keys |= (temp << i);
  }
  digitalWrite(SVN_STROBE, HIGH);
  return keys;
}
// 在按鈕狀態穩定時返回其狀態
byte get_Button_Debounce(){ 
  byte state, previousState = get_Button();
  for(int8_t counter = 0; counter < debounceDelay; counter++){
    // delay(1); // 等待 1 毫秒
    state = get_Button();
    if(state != previousState){ 
      counter = 0;
      previousState = state;
    }
  }
  return state;
}
// 寫入圖形到特定七段顯示器上
void setSegNum(byte seg_address, byte pattern) {
  digitalWrite(SVN_STROBE, LOW);
  sendByte(seg_address);
  sendByte(pattern);
  digitalWrite(SVN_STROBE, HIGH);
}
// 重制顯示器
void resetDisplay(){
  for(int8_t i = 0; i < 8; i++){
    setSegNum(0xC0 + i*2, 0x00);
  }
}

/*
// # Buzzer
void playTone(int frequency, int8_t duration) {
  if (frequency == 0) noTone(BUZZER_PIN);
  else tone(BUZZER_PIN, frequency, duration);
  toneDuration = duration;
}
void playMelody(unsigned long currentMillis){
  if (currentMillis - toneStartTime >= toneDuration) {
    // Start a new tone
    int noteDuration = 1000 / noteDurations[currentTone];
    playTone(melody[currentTone], noteDuration);
    toneStartTime = currentMillis;
    toneDuration = noteDuration;
    currentTone = (currentTone+1) % melody_size;
  }
}
*/

// ================= Main menu =================
int8_t curMarquee = 0; // 目前選取遊戲
void setGame(){
  for(int8_t i = 0; i < 2; i++){
    for(int8_t j = 0; j < 2; j++){
      String GameName;
      switch(i*2+j){
        case 0: GameName = "Arkanoid"; break;
        case 1: GameName = "Snake"; break;
        case 2: GameName = "Flappy Bird"; break;
        case 3: GameName = "music game"; break;
        default: break;
      }
      games[i][j] = Game(30+j*120, 70+i*120, 60, 60, ILI9341_BLUE, GameName);
    }
  }
}
void displayMenu(){
  tft.fillScreen(ILI9341_BLACK);
  for(int8_t i = 0; i < 2; i++){
    for(int8_t j = 0; j < 2; j++){
      games[i][j].drawGame(tft);
      games[i][j].drawName(tft);
    }
  }
  curMarquee = 0;
  drawMarquee(curMarquee, ILI9341_GREEN);
  tft.setCursor(0, tftHeight-10);
  tft.setTextSize(1);
  tft.setTextColor(ILI9341_WHITE);
  tft.print(F(" S1:Left|S2:Up|S3:Down|S4:Right|S8:Enter"));
}
void drawMarquee(int8_t Marquee, int color){ // 選取框
  // ILI9341_GREEN : display, ILI9341_BLACK : delete
  int8_t i = Marquee/2, j = Marquee%2;
  tft.fillRect(games[i][j].x-2, games[i][j].y-2, games[i][j].width+4, 2, color); // Top
  tft.fillRect(games[i][j].x+games[i][j].width, games[i][j].y, 2, games[i][j].height, color); // Right
  tft.fillRect(games[i][j].x-2, games[i][j].y+games[i][j].height, games[i][j].width+4, 2, color); // Bottom
  tft.fillRect(games[i][j].x-2, games[i][j].y, 2, games[i][j].height, color); // Left
}
void moveMarquee(byte buttonState){
  int8_t i = curMarquee/2, j = curMarquee%2;
  int8_t ni = i, nj = j;

  switch(buttonState){
    case 0x01: nj--; break; // Left
    case 0x02: ni--; break; // Up
    case 0x04: ni++; break; // Down
    case 0x08: nj++; break; // Right
    default: return;
  }
  if(ni<0 || ni >=2 || nj<0 || nj >=2) return;

  int8_t newMarquee = ni*2+nj;
  if(newMarquee == curMarquee) return;

  drawMarquee(curMarquee, ILI9341_BLACK);
  drawMarquee(newMarquee, ILI9341_GREEN);
  curMarquee = newMarquee;
}


// ================= Arkanoid =================
float xPos = 0.0, yPos = 0.0;
float xPosLast = 0.0, yPosLast = 0.0;
float xVel = 0.0, yVel = 0.0;
int8_t topBorder = 20;
int8_t batWidth = 50;
int8_t batHeight = 7;
int batX = (tftWidth-batWidth)/2;
int batY = tftHeight - batHeight - 30;
int8_t ballSize = 3;
int8_t playerLives = 3;
int playerScore = 0;
int8_t level = 0;

void Ark_initGame(){
  tft.fillScreen(ILI9341_BLACK);
  tft.drawFastHLine(0, topBorder-1, tftWidth, ILI9341_BLUE);
  tft.setCursor(0, 5);
  tft.setTextSize(1);
  tft.setTextColor(ILI9341_WHITE);
  tft.print(F("SCORE :"));
  tft.setCursor((tftWidth/2) - 40, 5);
  tft.print(F("LIVES :"));
  tft.setCursor((tftWidth/2) + 50, 5);
  tft.print(F("LEVEL :"));

  batY = tftHeight - batHeight -30;
  playerLives = 3;
  playerScore = 0;
  level = 0;

  Ark_drawLives();
  Ark_drawScore();
  Ark_drawLevel();

  tft.fillRect(batX, batY, batWidth, batHeight, ILI9341_RED);

  Ark_initGameBoard();
}
void Ark_initGameBoard() {
  int8_t score;
  int colour;
  Ark_clearOldBallPos();
  xPosLast = xPos = 0;
  yPosLast = yPos = 90;
  xVel = 2;
  yVel = 2 + level;

  for(int8_t row=0; row < min(level+1, 5); row++){
    for (int8_t col=0; col < 12; col++){
      switch(row){
        case 0:
        case 1:
          colour = ILI9341_BLUE;
          score = 50;
          break;
        case 2:
        case 3:
          colour = ILI9341_MAGENTA;
          score = 30;
          break;
        case 4:
        case 5:
          colour = ILI9341_YELLOW;
          score = 10;
          break;
      }
      blocks[row][col] = Block(col*20, (row*10)+30, 19, 9, colour, score);
    }
  }
}
void Ark_clearOldBallPos(){
  tft.fillCircle(round(xPosLast), round(yPosLast), ballSize, ILI9341_BLACK);
}
void Ark_moveBall(){
  float newX, newY;
  newX = xPos + xVel;
  newY = yPos + yVel;
  if (newX < (float)ballSize){
    newX = (float)ballSize;
    xVel = -xVel;
  }
  if (newX > (float)(tftWidth - ballSize - 1)){
    newX = (float)(tftWidth - ballSize - 1);
    xVel = -xVel;
  }
  if (newY < topBorder + (float)ballSize){
    newY = topBorder + (float)ballSize;
    yVel = -yVel;
  }
  if ((round(newX) != round(xPosLast)) || (round(newY) != round(yPosLast))){
    // draw ball
    Ark_clearOldBallPos();
    tft.fillCircle(round(newX), round(newY), ballSize, ILI9341_GREEN);
    xPosLast = newX;
    yPosLast = newY;
  }
  xPos = newX;
  yPos = newY;
}
void Ark_drawScore(){
  // clear old score
  tft.fillRect(50,5,25,10,ILI9341_BLACK);
  // print new score
  tft.setCursor(50,5);
  tft.setTextSize(1);
  tft.setTextColor(ILI9341_WHITE);
  tft.print(playerScore);
}
void Ark_drawLives(){
  // clear old lives
  tft.fillRect((tftWidth/2)+10,5,20,10,ILI9341_BLACK);
  // print new score
  tft.setCursor((tftWidth/2)+10,5);
  tft.setTextSize(1);
  tft.setTextColor(ILI9341_WHITE);
  tft.print(playerLives);
}
void Ark_drawLevel(){
  // clear old level
  tft.fillRect(tftWidth-25,5,25,10,ILI9341_BLACK);
  // print new score
  tft.setCursor(tftWidth-25,5);
  tft.setTextSize(1);
  tft.setTextColor(ILI9341_WHITE);
  tft.print(level + 1);
}
void Ark_newBall(){
  xPos = 0;
  yPos = 90;
  xVel = yVel = 2;
  Ark_moveBall();
  delay(1000); // debug, new state : wait btn
}
boolean Ark_checkBallLost(){
  return yPos > tftHeight + ballSize;
}
void Ark_moveBat(byte buttonState) {
  int8_t dis = 0; // 位移
  if (buttonState == 0x01) {
    dis = -1*min(5, batX);
    tft.fillRect(batX+dis, batY, abs(dis), batHeight, ILI9341_RED);
    tft.fillRect(batX+dis+batWidth, batY, abs(dis), batHeight, ILI9341_BLACK);
  } else if (buttonState == 0x08) {
    dis = min(5, tftWidth - (batX+batWidth));
    tft.fillRect(batX+batWidth, batY, dis, batHeight, ILI9341_RED);
    tft.fillRect(batX, batY, dis, batHeight, ILI9341_BLACK);
  }
  batX += dis;
}
// bounding box collision detection
boolean Ark_checkCollision(int x1, int y1, int width1, int height1, int x2, int y2, int width2, int height2){
  return (((x2 + width2) >= x1) && (x2 <= (x1 + width1)))
      && (((y2 + height2) >= y1) && (y2 <= (y1 + height1)));
}
void Ark_checkHitBat(){
  // check bat and bottom half of ball
  float xInc;
  boolean hit = Ark_checkCollision(batX, batY, batWidth, batHeight, (int)round(xPos)-ballSize, (int)round(yPos), ballSize*2, ballSize);
  if (hit) {
    // reverse ball y direction but increase speed
    yVel += 0.05;
    if (yVel > 2 + level){
      yVel = 2 + level;
    }
    yVel = -yVel;
    // rounded bounce
    xInc = (xPos - (float)(batX + (batWidth / 2))) / (float)batWidth;
    xVel += 6 * xInc;
    if (abs(xVel) > 6){
      if (xVel < 0) {
        xVel = -6;
      } else {
        xVel = 6;
      }
    }
    // make sure ball not hitting bat
    yPos = (float)(batY - ballSize -1);
  }
}
void Ark_checkHitBlock(){
  for (int8_t row=0; row < min(level+1, 5); row++){
    for (int8_t col=0; col<12; col++){
      if (blocks[row][col].isActive && blocks[row][col].isHit(xPos,yPos, ballSize*2,ballSize*2)){
        blocks[row][col].removeBlock();
        playerScore += blocks[row][col].score;
        Ark_drawScore();
        yVel = -yVel;
        return;
      }
    }
  }
}
boolean Ark_checkAllBlocksHit(){
  for (int8_t row = 0; row < min(level+1, 5); row++){
    for (int8_t col = 0; col < 12; col++){
      if (blocks[row][col].isActive){
        return false;
      }
    }
  }
  return true; 
}
void Ark_showLevelUp(){
  int textWidth = 102;
  int textHeight = 16;
  int textX = (tftWidth-textWidth)/2;
  int textY = (tftHeight-textHeight)/2;
  
  tft.setCursor(textX, textY);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  tft.print(F("Level Up!"));

  delay(1000);

  // clear
  tft.fillRect(textX, textY, textWidth, textHeight, ILI9341_BLACK);
}

// ================= snake =================
// 240 = 4+ 1+11*21 +4
int SNK_screen_width = 232; // 視窗寬度
int SNK_screen_index = 4;   // 視窗位置
int SNK_cell_width = 11;    // 格子寬度(含框線)
int8_t SNK_cell_size = 21;  // 格子大小
Grid grid; // 格子狀態 : 0=無蛇, 1=上, 2=右, 3=下, 4=左
int8_t SNK_head_index[2]; // 蛇的頭部座標
int8_t SNK_tail_index[2]; // 蛇的尾巴座標
int8_t SNK_fruit_index[2];  // 果實座標
int8_t SNK_dir = 0; // 目前方向: 0=上, 1=右, 2=下, 3=左
int SNK_score = 0;
bool SNK_Grows = false; // 蛇成長
unsigned long SNK_lastUpdate = millis(); // 上次更新

// 繪製初始遊戲畫面
void drawGameScreen(){
  tft.fillScreen(ILI9341_BLACK);
  tft.drawRect(SNK_screen_index, SNK_screen_index, SNK_screen_width, SNK_screen_width, ILI9341_WHITE);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  tft.setCursor(5, 240);
  tft.print(F("Press any button to"));
  tft.setCursor(5, 260);
  tft.print(F("play.     S8: Exit"));
  tft.setCursor(5, 280);
  tft.print(F("S1: left  S4: right"));
  tft.setCursor(5, 300);
  tft.print(F("S2: up    S3: down"));
}
// 重制遊戲
void resetGame(){
  SNK_score = 0;
  SNK_dir = 0;
  for(int8_t i = 5; i < 8; i++){
    setSegNum(0xC0 + i*2, 0x00);
  }

  grid.reset();
  SNK_head_index[0] = SNK_cell_size / 2;
  SNK_head_index[1] = SNK_cell_size / 2;
  SNK_tail_index[0] = SNK_cell_size / 2;
  SNK_tail_index[1] = SNK_cell_size / 2 + 2;
  for(int8_t i = 0; i < 3; i++){
    grid.setBlockState(SNK_head_index[0], SNK_head_index[1] + i, 1);
    tft.fillRect(
      SNK_screen_index + SNK_head_index[0]*SNK_cell_width + 1, 
      SNK_screen_index + (SNK_head_index[1] + i)*SNK_cell_width + 1, 
      SNK_cell_width-1, SNK_cell_width-1, ILI9341_GREEN);
  }
  randomFruit();
  drawFruit();
  displayScore();
}

// 於七段顯示器上顯示 SCORE 字樣
void segScore() {
  byte pattern[5] = {
    0b01101101,
    0b00111001,
    0b00111111,
    0b01110111,
    0b01111001};
  for(int8_t i = 0; i < 5; i++) setSegNum(0xC0 + i*2, pattern[i]);
}
// 於七段顯示器上顯示分數
void displayScore() {
  int tscore = SNK_score, tSeg = 7;
  while(tscore){
    setSegNum(0xC0 + tSeg*2, SVN_number[tscore % 10]);
    tscore /= 10;
    tSeg--;
    if (tSeg == 4) break;
  }
}

int8_t get_directions(byte buttonState){ // 回傳新方向
  if((buttonState == 0x08) && SNK_dir != 3) return 1; // 右 S4
  if((buttonState == 0x04) && SNK_dir != 0) return 2; // 下 S3
  if((buttonState == 0x02) && SNK_dir != 2) return 0; // 上 S2
  if((buttonState == 0x01) && SNK_dir != 1) return 3; // 左 S1
  return SNK_dir;
}
bool moveHead(){ // 撞到回傳 true
  int8_t new_x = SNK_head_index[0];
  int8_t new_y = SNK_head_index[1];

  switch(SNK_dir){
    case 0: new_y--; break;
    case 1: new_x++; break;
    case 2: new_y++; break;
    case 3: new_x--; break;
  }

  // 檢查是否撞牆或撞到自己
  if (new_x < 0 || new_y < 0 || new_x >= SNK_cell_size || new_y >= SNK_cell_size || grid.getBlockState(new_x, new_y) != 0) {
    return true;
  }

  // 將方向存入原始位置狀態
  grid.setBlockState(SNK_head_index[0], SNK_head_index[1], SNK_dir+1);
  SNK_head_index[0] = new_x;
  SNK_head_index[1] = new_y;
  return false;
}
void drawHead(){
  tft.fillRect(
    SNK_screen_index + SNK_head_index[0]*SNK_cell_width + 1, 
    SNK_screen_index + SNK_head_index[1]*SNK_cell_width + 1, 
    SNK_cell_width-1, SNK_cell_width-1, ILI9341_GREEN);
}
void deleteTail(){
  tft.fillRect(
    SNK_screen_index + SNK_tail_index[0]*SNK_cell_width + 1, 
    SNK_screen_index + SNK_tail_index[1]*SNK_cell_width + 1, 
    SNK_cell_width-1, SNK_cell_width-1, ILI9341_BLACK);
}
void moveTail(){
  int8_t new_x = SNK_tail_index[0];
  int8_t new_y = SNK_tail_index[1];

  switch(grid.getBlockState(SNK_tail_index[0], SNK_tail_index[1])){
    case 1: new_y--; break;
    case 2: new_x++; break;
    case 3: new_y++; break;
    case 4: new_x--; break;
  }
  // 舊尾巴位置狀態設成 0
  grid.setBlockState(SNK_tail_index[0], SNK_tail_index[1], 0);
  SNK_tail_index[0] = new_x;
  SNK_tail_index[1] = new_y;
}
void drawFruit(){
  tft.fillRect(
    SNK_screen_index + SNK_fruit_index[0]*SNK_cell_width + 1, 
    SNK_screen_index + SNK_fruit_index[1]*SNK_cell_width + 1, 
    SNK_cell_width-1, SNK_cell_width-1, ILI9341_RED);
}
bool eatFruit(){ // 是否吃到果實
  return SNK_head_index[0] == SNK_fruit_index[0] && SNK_head_index[1] == SNK_fruit_index[1];
}
void randomFruit() { // 隨機生成果實
  randomSeed(millis());
  SNK_fruit_index[0] = random(0, SNK_cell_size);
  SNK_fruit_index[1] = random(0, SNK_cell_size);
  // 檢查是否與蛇重疊
  while(grid.getBlockState(SNK_fruit_index[0], SNK_fruit_index[1]) != 0){
    SNK_fruit_index[0] = random(0, SNK_cell_size);
    SNK_fruit_index[1] = random(0, SNK_cell_size);
  }
}


// ================= flappy bird =================
/*  變數  */
int FLY_score = 0;      // 分數
int FLY_lastScore = 0;  // 之前分數(判斷是否更新顯示)
int8_t FLY_lifes = 3;      // 目前生命
float FLY_gravity = 1.5;// 重力加速度(小數)
//  flappy_bird
int FLY_bird_x = 50;
int FLY_bird_y = 290;   // 圓心座標
int8_t FLY_bird_size = 3;  // 半徑
float FLY_bird_v = 0;   // 速度(x軸, 小數)
//  方格
int FLY_box_x = 0, FLY_box_y = 0;
int8_t FLY_box_width = 10; // 寬度(y軸)
int8_t FLY_box_v = 4;      // 速度(y軸, 整數)
float FLY_box_fv = 4;   // 速度(y軸, 小數)
float FLY_box_a = 0.5;  // 加速度(y軸, 小數)

/*  函數  */
void FLY_gameReset(){ // 遊戲重啟
  FLY_score = 0;
  FLY_lastScore = 0;
  FLY_lifes = 3;
}
void FLY_objeckReset(){ // 物件重製
  FLY_bird_x = 50;
  FLY_bird_v = 0;
  FLY_box_x = 0;
  FLY_box_y = 0;
  FLY_box_v = 4;
  FLY_box_fv = 4.0;
}
void FLY_displayScore(){ // 7segment 顯示分數
  // lifes
  setSegNum(0xC0, SVN_number[0]);
  setSegNum(0xC2, SVN_number[FLY_lifes]);

  // score
  if(FLY_score == 0){
    setSegNum(0xCE, SVN_number[0]);
    return;
  }
  int num = abs(FLY_score);
  int8_t digits = 0;
  while(num){
    setSegNum(0xCE - digits*2, SVN_number[num%10]);
    num/=10;
    digits++;
  }
  if(FLY_score < 0) { // "-"
    setSegNum(0xCE - digits*2, 0b01000000);
  }
}
void FLY_birdDie(){ // 死亡畫面
  tft.setRotation(3); // Rotate 180 degrees
  tft.fillScreen(ILI9341_BLACK);
  tft.setCursor(40, 50);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(4);
  tft.print(F("Game Over"));
  tft.setCursor(40, 100);
  tft.setTextSize(2);
  tft.print(F("Score: "));
  tft.print(FLY_score);
  tft.setCursor(40, 130);
  tft.setTextSize(2);
  tft.print(F("Lifes: "));tft.print(FLY_lifes);tft.print(F(" / 3"));
  tft.setRotation(0);
}
void FLY_gameover(){ // 遊戲結束畫面
  tft.setRotation(3); // Rotate 180 degrees
  tft.setCursor(40, 160);
  tft.setTextColor(ILI9341_ORANGE);
  tft.setTextSize(3);
  if(FLY_score >= 50) tft.print(F("Congratulations"));
  else tft.print(F("Try again!!"));
  
  tft.setTextSize(2);
  tft.setTextColor(ILI9341_WHITE);
  tft.setCursor(0, 200);
  tft.print(F("Press button to play again"));
  tft.setCursor(0, 220);
  tft.print(F("Or press S8 to exit"));
  tft.setRotation(0);
}
bool FLY_checkHit(){ // 是否撞到方塊或超出(是否死亡
  static bool get_Score = false;
  if(FLY_box_y+FLY_box_width >= FLY_bird_y && FLY_box_y < FLY_bird_y){ // 方塊介於偵測點
    if(FLY_bird_x > FLY_box_x && FLY_bird_x < FLY_box_x+50){ // 鳥在間隙之間
      // Serial.print("get_Score: "); Serial.print(get_Score);Serial.print(", FLY_box_y: "); Serial.println(FLY_box_y);
      if(FLY_box_y+FLY_box_width-FLY_box_v <= FLY_bird_y){ // 方塊剛進入偵測點 - 紀錄
        get_Score = true;
      }
      if(FLY_box_y+FLY_box_v>=FLY_bird_y && get_Score){ // 方塊剛離開偵測點(鳥通過方塊) - 獲得分數
        FLY_score+=10;
        get_Score=false;
      }
    }else{ // 鳥不在間隙之間(鳥撞到方塊(上下))
      get_Score = false;
      FLY_score -= 10;
      FLY_lifes--;
      return true;
    }
  }else if(FLY_bird_x > 250 || FLY_bird_x < 0){ // 鳥超出地圖
    get_Score = false;
    FLY_score -= 15;
    FLY_lifes--;
    return true;
  }else if(FLY_score > 300){ // 分數到達上限, 強制結束
    get_Score = false;
    FLY_lifes = 0;
    return true;
  }
  return false;
}
void FLY_moveBox(){ // 方塊移動
  tft.fillRect(0, FLY_box_y+FLY_box_width, FLY_box_x, FLY_box_v, ILI9341_YELLOW);
  tft.fillRect(FLY_box_x+50, FLY_box_y+FLY_box_width, tftWidth-FLY_box_x-50, FLY_box_v, ILI9341_YELLOW);
  tft.fillRect(0, FLY_box_y-FLY_box_v, FLY_box_x, FLY_box_v, ILI9341_BLACK);
  tft.fillRect(FLY_box_x+50, FLY_box_y-FLY_box_v, tftWidth-FLY_box_x-50, FLY_box_v, ILI9341_BLACK);
}
void FLY_moveBird(byte buttonState){ // flappy_bird 移動
  //  delete bird
  tft.fillCircle(FLY_bird_x, FLY_bird_y, FLY_bird_size, ILI9341_BLACK);

  if(buttonState == 0x08){ // S4
    FLY_bird_v = -8; // flapping wings
  }
  FLY_bird_v += FLY_gravity;
  FLY_bird_v = min(FLY_bird_v, 20); // upper limit
  FLY_bird_x += (int)FLY_bird_v;

  // display bird
  tft.fillCircle(FLY_bird_x, FLY_bird_y, FLY_bird_size, ILI9341_WHITE);
}


// ================= music game =================
int MU_scale[] = {NOTE_C4, NOTE_D4, NOTE_E4, NOTE_F4, NOTE_G4, NOTE_A4, NOTE_B4}; // 音階
int MU_melody[] = {
  NOTE_C4, NOTE_C4, NOTE_G4, NOTE_G4, NOTE_A4, NOTE_A4, NOTE_G4, 
  NOTE_F4, NOTE_F4, NOTE_E4, NOTE_E4, NOTE_D4, NOTE_D4, NOTE_C4, 
  NOTE_G4, NOTE_G4, NOTE_F4, NOTE_F4, NOTE_E4, NOTE_E4, NOTE_D4, 
  NOTE_G4, NOTE_G4, NOTE_F4, NOTE_F4, NOTE_E4, NOTE_E4, NOTE_D4, 
  NOTE_C4, NOTE_C4, NOTE_G4, NOTE_G4, NOTE_A4, NOTE_A4, NOTE_G4, 
  NOTE_F4, NOTE_F4, NOTE_E4, NOTE_E4, NOTE_D4, NOTE_D4, NOTE_C4
}; // 旋律
int8_t MU_scaleSize = sizeof(MU_scale)/sizeof(int);   // 音階陣列大小
int8_t MU_melodySize = sizeof(MU_melody)/sizeof(int); // 旋律陣列大小
byte MU_beat = 180; // 速度
unsigned int MU_speed = 60000/MU_beat; // 音符長度
int MU_topic[10]; // 隨機題目
int MU_reply[10]; // 玩家回覆
int8_t MU_replyCount = 0; // 玩家已輸入音符數量
int8_t MU_lifes = 3; // 玩家生命值
int8_t MU_level = 5; // 需答題之音符數量(MU_level-4=目前關卡)
void MU_reset(){ // 初始畫面
  tft.fillScreen(ILI9341_GREENYELLOW);
  tft.fillRect(0, 0, tftWidth, 70, ILI9341_WHITE);
  for(int8_t i = 0; i < 4; i++){
    tft.fillRect(15+60*i, 0, 30, 70, ILI9341_BLACK);
  }
  MU_lifes = 3;
  MU_level = 5;
  tft.setTextColor(ILI9341_RED);
  tft.setTextSize(4);
  tft.setCursor(45, 150);
  tft.print(F("Level"));
  tft.setCursor(175, 150);
  tft.print(MU_level-4);
  tft.fillCircle(80, 230, 10, ILI9341_RED);
  tft.fillCircle(120, 230, 10, ILI9341_RED);
  tft.fillCircle(160, 230, 10, ILI9341_RED);
  tft.setTextColor(ILI9341_ORANGE);
  tft.setTextSize(3);
  tft.setCursor(5, 280);
  tft.print(F("press s8 EXIT"));
}
void MU_countdown(){ // 倒數畫面
  tft.setTextSize(5);
  for(int8_t i = 3; i >= 1; i--){
    // display "i"
    tft.setCursor(100, 100);
    tft.setTextColor(ILI9341_ORANGE);
    tft.print(i);
    delay(1000);

    // delete "i"
    tft.setCursor(100, 100);
    tft.setTextColor(ILI9341_GREENYELLOW);
    tft.print(i);
    delay(1000);
  }

  // display "start!"
  tft.setTextSize(4);
  tft.setCursor(50, 100);
  tft.setTextColor(ILI9341_ORANGE);
  tft.print(F("start!"));
  delay(1000);
}
void MU_playerTurn(){ // 玩家回合畫面
  // delete "start!"
  tft.setCursor(50, 100);
  tft.setTextColor(ILI9341_GREENYELLOW);
  tft.print(F("start!"));

  // display "your turn!"
  tft.setTextSize(3);
  tft.setCursor(40, 100);
  tft.setTextColor(ILI9341_ORANGE);
  tft.print(F("your turn!"));
}
void MU_wrong(){ // 回答錯誤畫面
  // delete "your turn!"
  tft.setCursor(40, 100);
  tft.setTextColor(ILI9341_GREENYELLOW);
  tft.setTextSize(3);
  tft.print(F("your turn!"));

  // display "wrong"
  tft.setCursor(60, 100);
  tft.setTextColor(ILI9341_ORANGE);
  tft.setTextSize(4);
  tft.print(F("WRONG"));

  MU_playNote(MU_scale[0], MU_speed);
  delay(100);
  MU_playNote(MU_scale[0], MU_speed);

  MU_lifes--;
  // Serial.println(MU_lifes);

  // delete "wrong"
  tft.setCursor(60, 100);
  tft.setTextColor(ILI9341_GREENYELLOW);
  tft.setTextSize(4);
  tft.print(F("WRONG"));

  if(MU_lifes == 2){
    tft.fillCircle(160, 230, 10, ILI9341_GREENYELLOW);
  }else if(MU_lifes == 1){
    tft.fillCircle(120, 230, 10, ILI9341_GREENYELLOW);
  }else if(MU_lifes <= 0){
    tft.fillCircle(80, 230, 10, ILI9341_GREENYELLOW);
  }
}
void MU_correct(){ // 回答正確畫面
  // delete "your turn!"
  tft.setCursor(40, 100);
  tft.setTextColor(ILI9341_GREENYELLOW);
  tft.setTextSize(3);
  tft.print(F("your turn!"));
  
  // display "bingo"
  tft.setCursor(60, 100);
  tft.setTextColor(ILI9341_ORANGE);
  tft.setTextSize(4);
  tft.print(F("BINGO"));

  for(int8_t i = 0; i < MU_scaleSize; i++){
    MU_playNote(MU_scale[i], MU_speed/2);
  }
  
  // delete "bingo"
  tft.setCursor(60, 100);
  tft.setTextColor(ILI9341_GREENYELLOW);
  tft.setTextSize(4);
  tft.print(F("BINGO"));

  // delete MU_level
  tft.setCursor(175, 150);
  tft.setTextColor(ILI9341_GREENYELLOW);
  tft.setTextSize(4);
  tft.print(MU_level-4);

  MU_level++;
  if(MU_level > 9) return;

  // display MU_level
  tft.setCursor(175, 150);
  tft.setTextColor(ILI9341_RED);
  tft.setTextSize(4);
  tft.print(MU_level-4);
}
void MU_win(){ // 通關畫面
  tft.fillScreen(ILI9341_PINK);
  tft.setTextColor(ILI9341_BLUE);
  tft.setTextSize(4);
  tft.setCursor(50, 75);
  tft.print(F("you're"));
  tft.setCursor(50, 125);
  tft.print(F("win"));
  tft.setCursor(50, 175);
  tft.print(F(":)"));
  for(int8_t i = 0; i < MU_scaleSize; i++){
    MU_playNote(MU_scale[i], MU_speed/2);
  }
  delay(100);
  for(int8_t i = MU_scaleSize-1; i >= 0; i--){
    MU_playNote(MU_scale[i], MU_speed/2);
  }
  delay(3000);
}
void MU_lose(){ // 失敗畫面
  tft.fillScreen(ILI9341_RED);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(4);
  tft.setCursor(50, 75);
  tft.print(F("you're"));
  tft.setCursor(50, 125);
  tft.print(F("lose"));
  tft.setCursor(50, 175);
  tft.print(F(":("));
  delay(3000);
}
void MU_setMusic(){ // 選定音樂片段
  randomSeed(millis());
  int8_t start = random(0, MU_melodySize);
  for(int8_t i = 0; i < MU_level; i++){
    MU_topic[i] = MU_melody[(start+i)%MU_melodySize];
  }
}
void MU_play_music(){ // 播放選定音樂片段
  for(int8_t i = 0; i < MU_level; i++){
    MU_playNote(MU_topic[i], MU_speed);
    // Serial.print(MU_topic[i]);
    // Serial.print(", ");
    delay(MU_speed/2);
  }
  // Serial.println();
}
void MU_play_btn_music(byte hit) { // 播放按下按鍵音樂
  for (int8_t i = 0; i < 8; i++) {
    if (hit & (0x01 << i)) { 
      tft.fillRect(15+30*i, 0, 30, 70, ILI9341_LIGHTGREY);
      MU_reply[MU_replyCount] = MU_scale[i];
      MU_playNote(MU_scale[i], MU_speed);
      tft.fillRect(15+30*i, 0, 30, 70, i%2 ? ILI9341_WHITE : ILI9341_BLACK);
      break;
    }
  }
}
boolean MU_check_note(){ // 回答是否正確
  for(int8_t i = 0; i < MU_level; i++){
    // Serial.print(MU_reply[i]);
    if(MU_reply[i] != MU_topic[i]){
      return false;
    }
  }
  return true;
}
void MU_playNote(int note, int duration){
  tone(BUZZER_PIN, note, duration); 
  delay(duration);
}

// ================= loop =================
int8_t State = 0;
unsigned long lastFrame = millis();
void loop(void) {
  unsigned long currentMillis = millis();
  // playMelody(currentMillis); // music

  if (currentMillis - lastFrame >= 20) {
    byte buttonState = get_Button_Debounce();
    lastFrame = currentMillis;
    
    switch(State){
      // Main menu
      case 0: // start
        State = 1;
        break;

      case 1: // display Main menu
        resetDisplay();
        displayMenu();
        State = 2;
        break;

      case 2: // wait press button to move or enter
        if(buttonState == 0x80){ // in to the game
          switch(curMarquee){
            case 0 : State = 10; break;
            case 1 : State = 20; break;
            case 2 : State = 30; break;
            case 3 : State = 40; break;
          }
          break;
        }
        if(buttonState != 0x00){
          moveMarquee(buttonState);
        }
        break;

      // game 1 : Arkanoid
      case 10: // start
        tft.fillScreen(ILI9341_BLACK);
        State = 11;
        break;

      case 11: // press button to play
        tft.fillRect(0, (tftHeight/2)-20, tftWidth, 50, ILI9341_GREEN);
        tft.setCursor(0, (tftHeight/2)-8);
        tft.setTextSize(2);
        tft.setTextColor(ILI9341_WHITE);
        tft.print(F("PRESS BUTTON TO PLAY"));
        tft.setCursor(30, (tftHeight/2)+16);
        tft.setTextSize(1);
        tft.print(F("S1 : LEFT, S4 : RIGHT, S8 : EXIT"));
        State = 12;
        break;

      case 12: // wait for press button to play
        if(buttonState == 0x80) {
          State = 1; // Return to menu
          break;
        }
        if(buttonState != 0x00) {
          Ark_initGame();
          State = 13;
        }
        break;

      case 13: // playing
        if(buttonState == 0x80) {
          State = 15;
          break;
        }
        Ark_moveBall();
        Ark_moveBat(buttonState);
        Ark_checkHitBat();
        Ark_checkHitBlock();
        if (Ark_checkBallLost()){
          playerLives--;
          Ark_drawLives();
          if (playerLives > 0){
            Ark_newBall();
          } else {
            State = 15; // end game
          }
        }
        if (Ark_checkAllBlocksHit()){
          State = 14;
        }
        break;

      case 14: // new blocks
        Ark_showLevelUp();
        level++;
        Ark_drawLevel();
        Ark_initGameBoard();
        State = 13;
        break;

      case 15: // end
        tft.fillScreen(ILI9341_BLACK);
        tft.setCursor((tftWidth/2)-100, 100);
        tft.setTextSize(2);
        tft.setTextColor(ILI9341_WHITE);
        tft.print(F("You Scored : "));
        tft.print(playerScore);
        State = 11; // click to play
        break;

      // game 2 : Snake
      case 20: // start
        drawGameScreen(); // 繪製遊戲畫面
        segScore(); // 七段顯示 "SCORE"
        State = 21;
        break;

      case 21:  // 重制遊戲
        resetGame();
        displayScore();
        State = 22;
        break;

      case 22: // wait press button
        if(buttonState == 0x80){ // Exit
          State = 1;
        }else if(buttonState != 0x00){ // playing
          State = 23;
        }
        break;

      case 23: // playing
        if(buttonState == 0x80){ // game over
          State = 24;
        }else if(currentMillis - SNK_lastUpdate > 200) {
          SNK_lastUpdate = currentMillis;
          SNK_dir = get_directions(buttonState);
          if(!SNK_Grows){ // 蛇沒有成長
            deleteTail();
            moveTail();
          }
          SNK_Grows = false;
          if(moveHead()){ // game over
            State = 24;
            break;
          }
          drawHead();
          if(eatFruit()){ // 吃到果實
            SNK_Grows = true;
            randomFruit();
            drawFruit();
            SNK_score++;
            displayScore();
          }
        }
        break;

      case 24: // game over
        tft.setCursor(65, 100);
        tft.setTextColor(ILI9341_RED);
        tft.setTextSize(2);
        tft.print(F("GAME OVER"));
        delay(1000); // 防止直接跳出
        State = 25;
        break;

      case 25: // wait reset game
        if(buttonState == 0x80){ // Exit
          State = 1;
        }else if(buttonState != 0x00){ // reset game
          // reset screen
          tft.fillRect(
            SNK_screen_index + 1, SNK_screen_index + 1, 
            SNK_screen_width-2, SNK_screen_width-2, ILI9341_BLACK);
          State = 21;
        }
        break;

      // game 3 : Flappy Bird
      case 30: // start
        tft.fillScreen(ILI9341_BLACK);
        State = 31;
        break;

      case 31: // press button to play
        tft.setRotation(3);
        tft.setTextColor(ILI9341_WHITE);
        tft.setTextSize(4);
        tft.setCursor(20, 80);
        tft.print(F("Flappy Bird"));
        tft.setTextSize(2);
        tft.setCursor(40, 120);
        tft.print(F("Press button to play"));
        tft.setCursor(40, 140);
        tft.print(F("S4 : Fly"));
        tft.setCursor(40, 160);
        tft.print(F("S8 : Exit"));
        tft.setRotation(0);
        State = 32;
        break;

      case 32: // game reset
        FLY_gameReset();
        FLY_displayScore();
        State = 33;
        break;

      case 33: // wait player press button
        if(buttonState == 0x80) {
          State = 1; // Return to menu
        }else if(buttonState != 0x00) {
          tft.fillScreen(ILI9341_BLACK);
          FLY_objeckReset();
          State = 34; // playing
        }
        break;

      case 34: // playing
        if(buttonState == 0x80) {
          FLY_lifes--;
          FLY_displayScore();
          State = 35; // bird die
          break;
        }

        if(FLY_box_y >= 330){ // 方塊到達底部
          FLY_box_x = ((unsigned int)random()*1000)%160+50;
          FLY_box_y = 0;
          FLY_box_fv += FLY_box_a;
          FLY_box_v = (int)(FLY_box_fv);
        }
        FLY_box_y += FLY_box_v;

        FLY_moveBird(buttonState);
        FLY_moveBox();

        FLY_lastScore = FLY_score;
        if(FLY_checkHit()){ // bird die
          State = 35;
        }
        if(FLY_lastScore != FLY_score){
          FLY_displayScore();
        }
        break;

      case 35: // bird die
        FLY_birdDie();
        if(FLY_lifes <= 0){ // game over
          State = 36;
        }else{ // wait player press button
          tft.setRotation(3);
          tft.setTextColor(ILI9341_WHITE);
          tft.setTextSize(2);
          tft.setCursor(20, 180);
          tft.print(F("Press button to continue"));
          tft.setCursor(20, 200);
          tft.print(F("Or press S8 to exit"));
          tft.setRotation(0);
          State = 33;
        }
        break;

      case 36: // game over
        FLY_gameover();
        State = 32; // game reset
        break;
      
      // game 4 : music game
      case 40: // start
        State = 41;
        break;
      case 41: // reset
        MU_reset();
        State = 42;
        break;
      case 42: // playing music
        if(MU_level > 9){ // win
          State = 44;
          break;
        }
        if(MU_lifes <= 0){ // lose
          State = 45;
          break;
        }

        MU_countdown();
        MU_setMusic();
        MU_play_music();
        MU_playerTurn();
        State = 43; // player turn
        break;

      case 43: // player turn
        if(buttonState == 0x80) {
          State = 1; // Return to menu
          break;
        }
        if(buttonState != 0x00){
          MU_play_btn_music(buttonState);
          MU_replyCount++;
        }
        if(MU_replyCount >= MU_level){
          MU_replyCount = 0;
          MU_check_note() ? MU_correct() : MU_wrong();
          State = 42; // playing music
        }
        break;

      case 44: // win
        MU_win();
        State = 41; // reset
        break;

      case 45: // lose
        MU_lose();
        State = 41; // reset
        break;

      default:
        break;
    }
  }
}