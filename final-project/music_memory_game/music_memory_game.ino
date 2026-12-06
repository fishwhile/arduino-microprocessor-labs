//58行--exit

//seven-segment
const int stb=2;
const int dio=3;
const int clk=4;
const int speakerPin=A3;
#define TFT_CLK 13
#define TFT_MISO 11
#define TFT_MOSI 12
#define TFT_DC 10
#define TFT_CS 8
#define TFT_RST 9
//speaker

char noteNames[]={'C','D','E','F','G','a','b'};//corresponse with line 3
unsigned int freqencies[]={262,294,330,349,392,440,494};
const byte noteCount=sizeof(noteNames);//number of notes(7 here)

char score[]="CCGGaaGFFEEDDCGGFFEEDGGFFEEDCCGGaaGFFEEDDC"; //sheet music
const byte scoreCount=sizeof(score);//number of score
byte beat=180;//beats per miunte for eighth notes每分鐘要談幾個八分之一音符
unsigned int speed=60000/beat;//the time in ms for one beat
char temple[100];//取n個音符做隨機撥放音樂
static int count_times=0;
static int music_score=3;
static int level=5;
char rec_push[100];
//LCD
#define ILI9341_BLACK       0x0000  ///<   0,   0,   0
#define ILI9341_NAVY        0x000F  ///<   0,   0, 123
#define ILI9341_DARKGREEN   0x03E0  ///<   0, 125,   0
#define ILI9341_DARKCYAN    0x03EF  ///<   0, 125, 123
#define ILI9341_MAROON      0x7800  ///< 123,   0,   0
#define ILI9341_PURPLE      0x780F  ///< 123,   0, 123
#define ILI9341_OLIVE       0x7BE0  ///< 123, 125,   0
#define ILI9341_LIGHTGREY   0xC618  ///< 198, 195, 198
#define ILI9341_DARKGREY    0x7BEF  ///< 123, 125, 123
#define ILI9341_BLUE        0x001F  ///<   0,   0, 255
#define ILI9341_GREEN       0x07E0  ///<   0, 255,   0
#define ILI9341_CYAN        0x07FF  ///<   0, 255, 255
#define ILI9341_RED         0xF800  ///< 255,   0,   0
#define ILI9341_MAGENTA     0xF81F  ///< 255,   0, 255
#define ILI9341_YELLOW      0xFFE0  ///< 255, 255,   0
#define ILI9341_WHITE       0xFFFF  ///< 255, 255, 255
#define ILI9341_ORANGE      0xFD20  ///< 255, 165,   0
#define ILI9341_GREENYELLOW 0xAFE5  ///< 173, 255,  41
#define ILI9341_PINK        0xFC18  ///< 255, 130, 198
#include "SPI.h"
#include "Adafruit_GFX.h"
#include "Adafruit_ILI9341.h"
Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_MOSI, TFT_CLK, TFT_RST, TFT_MISO);

void setup() {
  // put your setup code here, to run once:
  pinMode(dio, OUTPUT);
  pinMode(clk, OUTPUT);
  pinMode(stb, OUTPUT);
  digitalWrite(stb, HIGH);
  digitalWrite(clk, HIGH);
  sendcommand(0x40); // 寫數據到暫存器：自動地址增加
  sendcommand(0x88); // 打開板子上顯示元件
  pinMode(speakerPin,OUTPUT);
  tft.begin();
  reset();
  Serial.begin(9600);
}
void screen(){
  tft.setCursor(40, 100);
  tft.setTextColor(ILI9341_GREENYELLOW);  //消失your turn!的字樣
  tft.setTextSize(3);
  tft.println("your turn!");
  
  tft.setCursor(5, 280);
  tft.setTextColor(ILI9341_ORANGE);  //消失your turn!的字樣
  tft.setTextSize(3);
  tft.println("press s8 EXIT");

  tft.setCursor(100, 100);
  tft.setTextColor(ILI9341_ORANGE);  //顯示3的字樣
  tft.setTextSize(5);
  tft.println("3");
  delay(1000);
  tft.setCursor(100, 100);
  tft.setTextColor(ILI9341_GREENYELLOW);  //消失3的字樣
  tft.setTextSize(5);
  tft.println("3");
  delay(1000);

  tft.setCursor(100, 100);
  tft.setTextColor(ILI9341_ORANGE);//顯示2的字樣  
  tft.setTextSize(5);
  tft.println("2");
  delay(1000);
  tft.setCursor(100, 100);
  tft.setTextColor(ILI9341_GREENYELLOW);//消失2的字樣  
  tft.setTextSize(5);
  tft.println("2");
  delay(1000);

  tft.setCursor(100, 100);
  tft.setTextColor(ILI9341_ORANGE);  //顯示1的字樣
  tft.setTextSize(5);
  tft.println("1");
  delay(1000);
  tft.setCursor(100, 100);
  tft.setTextColor(ILI9341_GREENYELLOW);  //消失1的字樣
  tft.setTextSize(5);
  tft.println("1");
  delay(1000);

  tft.setCursor(50, 100);
  tft.setTextColor(ILI9341_ORANGE);  //顯示start!的字樣
  tft.setTextSize(4);
  tft.println("start!");
  delay(1000);
  setMusic();//選定音樂片段
  play_five_music();
  
  tft.setCursor(50, 100);
  tft.setTextColor(ILI9341_GREENYELLOW);  //消失start!的字樣
  tft.setTextSize(4);
  tft.println("start!");
  tft.setCursor(40, 100);
  tft.setTextColor(ILI9341_ORANGE);  //顯示your turn!的字樣
  tft.setTextSize(3);
  tft.println("your turn!");
}
void loop() {
  // put your main code here, to run repeatedly:
  if(level>9){//過五關即為成功
    win();
  }
  screen();
  while(count_times<level){
    byte push = get_button(); // 取得按鍵狀態
    if(push){//有偵測到按下
      play_btn_music(push);
      count_times++;
    }
  }
  count_times=0;
  check_note();
}
void win(){
  tft.fillScreen(ILI9341_PINK);
  tft.setCursor(50, 75);
  tft.setTextColor(ILI9341_BLUE);  //顯示you're的字樣
  tft.setTextSize(4);
  tft.print("you're");
  tft.setCursor(50, 125);
  tft.setTextColor(ILI9341_BLUE);  //顯示win的字樣
  tft.setTextSize(4);
  tft.print("win");
  tft.setCursor(50, 175);
  tft.setTextColor(ILI9341_BLUE);  //顯示:)的字樣
  tft.setTextSize(4);
  tft.print(":)");
  for(int i=0;i<7;i++){
    playNote(noteNames[i],speed/2);
  }
  delay(100);
  for(int i=6;i>=0;i--){
    playNote(noteNames[i],speed/2);
  }
  delay(3000);
  reset();
}
void play_five_music(){
  for(int i=0;i<level;i++){
    int duration=speed;
    playNote(temple[i],duration);
    Serial.print("note:");
    Serial.println(temple[i]);
    delay(duration/2);
  }
}


void play_btn_music(byte hit) {
  for (int i = 0; i < 8; i++) { // 檢查八個位置
    byte rec = 0x01 << i; // 取得對應位置的按鍵狀態
    if (i == 7) { // 若按下重置按鍵（最右鍵）
      //reset(); // 退出遊戲
      break;
    }
    if ((rec & hit)) { 
      tft.fillRect((i*2+1)*15, 0, 30, 70, ILI9341_LIGHTGREY);//按下變色
      rec_push[count_times]=noteNames[i];
      playNote(noteNames[i],speed);
      tft.fillRect((i*2+1)*15, 0, 30, 70, i%2==0?ILI9341_BLACK:ILI9341_WHITE);//彈完後回復
      break;
    }
  }
  delay(1);
}
void check_note(){
  for(int i=0;i<level;i++){
    Serial.print(rec_push[i]);
  }
  boolean ch=false;
  for(int i=0;i<level;i++){
    if(rec_push[i]!=temple[i]){
      ch=true;
      break;
    }
  }
  delay(1000);
 
  if(ch){//wrong
    tft.setCursor(40, 100);
    tft.setTextColor(ILI9341_GREENYELLOW);  //消失your turn!的字樣
    tft.setTextSize(3);
    tft.println("your turn!");
    tft.setCursor(60, 100);
    tft.setTextColor(ILI9341_ORANGE);  //顯示wrong的字樣
    tft.setTextSize(4);
    tft.println("WRONG");
    playNote(noteNames[0],speed);
    delay(100);
    playNote(noteNames[0],speed);
    music_score--;
    Serial.println(music_score);
    tft.setCursor(60, 100);
    tft.setTextColor(ILI9341_GREENYELLOW);  //disappear wrong的字樣
    tft.setTextSize(4);
    tft.println("WRONG");
    if(music_score==2){
      tft.fillCircle(160, 230, 10, ILI9341_GREENYELLOW);
    }else if(music_score==1){
      tft.fillCircle(120, 230, 10, ILI9341_GREENYELLOW);
    }else if(music_score==0){
      tft.fillCircle(120, 230, 10, ILI9341_GREENYELLOW);
      delay(500);
      lose();
    }
  }else{//correct
    tft.setCursor(40, 100);
    tft.setTextColor(ILI9341_GREENYELLOW);  //消失your turn!的字樣
    tft.setTextSize(3);
    tft.println("your turn!");
    tft.setCursor(60, 100);
    tft.setTextColor(ILI9341_ORANGE);  //顯示bingo的字樣
    tft.setTextSize(4);
    tft.println("BINGO");
    for(int i=0;i<7;i++){
      playNote(noteNames[i],speed/2);
    }
    tft.setCursor(60, 100);
    tft.setTextColor(ILI9341_GREENYELLOW);  //disappear bingo的字樣
    tft.setTextSize(4);
    tft.println("BINGO");

    tft.setCursor(175, 150);
    tft.setTextColor(ILI9341_GREENYELLOW);  //顯示level num的字樣
    tft.setTextSize(4);
    tft.print(level-4);
    level++;
    if(level>9){
      return;
    }
    tft.setCursor(175, 150);
    tft.setTextColor(ILI9341_RED);  //顯示血量的字樣
    tft.setTextSize(4);
    tft.print(level-4);
    
  }
  delay(2000);
}
void lose(){
  tft.fillScreen(ILI9341_RED);
  tft.setCursor(50, 75);
  tft.setTextColor(ILI9341_WHITE);  //顯示血量的字樣
  tft.setTextSize(4);
  tft.print("you're");
  tft.setCursor(50, 125);
  tft.setTextColor(ILI9341_WHITE);  //顯示血量的字樣
  tft.setTextSize(4);
  tft.print("lose");
  tft.setCursor(50, 175);
  tft.setTextColor(ILI9341_WHITE);  //顯示血量的字樣
  tft.setTextSize(4);
  tft.print(":(");
  delay(3000);
  reset();
}
void reset(){
  tft.fillScreen(ILI9341_GREENYELLOW);
  tft.fillRect(215, 0, 30, 70, ILI9341_WHITE);
  tft.fillRect(195, 0, 30, 70, ILI9341_BLACK); //設定鋼琴塊
  tft.fillRect(165, 0, 30, 70, ILI9341_WHITE); 
  tft.fillRect(135, 0, 30, 70, ILI9341_BLACK); 
  tft.fillRect(105, 0, 30, 70, ILI9341_WHITE); 
  tft.fillRect(75, 0, 30, 70, ILI9341_BLACK); 
  tft.fillRect(45, 0, 30, 70, ILI9341_WHITE); 
  tft.fillRect(15, 0, 30, 70, ILI9341_BLACK);
  tft.fillRect(0, 0, 15, 70, ILI9341_WHITE);
  music_score=3;
  for (int i = 0; i < 8; i++) { // 把所有七段顯示器歸0
    setSegNum(0xC0 + i * 2, 0x00);
  }
  level=5;
  tft.setCursor(45, 150);
  tft.setTextColor(ILI9341_RED);  //顯示血量的字樣
  tft.setTextSize(4);
  tft.print("Level");
  tft.setCursor(175, 150);
  tft.setTextColor(ILI9341_RED);  //顯示血量的字樣
  tft.setTextSize(4);
  tft.print(level-4);
  tft.fillCircle(80, 230, 10, ILI9341_RED);
  tft.fillCircle(120, 230, 10, ILI9341_RED);
  tft.fillCircle(160, 230, 10, ILI9341_RED);
  
  // setSegNum(0xc0, num[0]);
  // setSegNum(0xc2, num[0]);
  // setSegNum(0xc4, num[0]);
  
}
//seven segment
void setSegNum(byte seg_address, byte pattern) {
  digitalWrite(stb, LOW);
  sendByte(seg_address); // 顯示位置
  sendByte(pattern); // 顯示圖形
  digitalWrite(stb, HIGH);
}

void sendByte(byte data) {
  for (byte i = 0; i < 8; i++) { // 連續傳 8bits 訊號
    digitalWrite(clk, LOW); // 當clock為HIGH->LOW的時候為輸出訊號
    digitalWrite(dio, (data & 1 ? HIGH : LOW)); // 根據 data 中最右邊的一位來決定在 dataPin 上輸出 HIGH 或 LOW
    data >>= 1; // 往右推一位
    digitalWrite(clk, HIGH); // 當clock為LOW->HIGH的時候為接收訊號
  }
}

void sendcommand(byte cmd) { // 初始設定
  digitalWrite(stb, LOW); // 開始接收訊號
  sendByte(cmd); // 發送指令
  digitalWrite(stb, HIGH); // 停止接收訊號
}
byte get_byte() {
  byte data = 0x00;
  pinMode(dio, INPUT);
  for (int i = 0; i < 8; i++) {
    digitalWrite(clk, LOW);
    if (digitalRead(dio)) {
      data |= (0x01 << i); // 讀取資料
    }
    digitalWrite(clk, HIGH);
  }
  pinMode(dio, OUTPUT);
  return data;
}

byte get_button() { // 取得按鍵狀態
  byte keys = 0x00;
  digitalWrite(stb, LOW);
  sendByte(0x42); // 讀鍵盤數據
  for (int i = 0; i < 4; i++) {
    byte tmp = get_byte();
    keys |= (tmp << i); // 讀取按鍵狀態
  }
  digitalWrite(stb, HIGH);
  return keys;
}
//speaker
void playNote(char note,int duration){
  for(int i=0;i<noteCount;i++){
    if(noteNames[i]==note){
      tone(speakerPin,freqencies[i],duration);//play the note 
    }
  }
  delay(duration);
}

void setMusic(){//選定音樂片段
  int start=random(0,scoreCount-level);//隨機開頭
  for(int i=start;i<start+level;i++){
    temple[i-start]=score[i];
  }
}

