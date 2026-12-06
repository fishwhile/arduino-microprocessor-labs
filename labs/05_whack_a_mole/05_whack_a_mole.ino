// const int stb=8;
// const int clk=7;
// const int dio=6;
// int num[10]={0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F}; //數字0-9的七段顯示器字形
// int interval=500;
// int debounceDelay=20;
// int address=random(0,6);
// void setup() {
//   // put your setup code here, to run once:
//   Serial.begin(9600);
//   pinMode(dio,OUTPUT);
//   pinMode(clk,OUTPUT);
//   pinMode(stb,OUTPUT);
//   digitalWrite(stb,HIGH);
//   digitalWrite(clk,HIGH);
//   sendcommand(0x40); //寫數據到暫存器：自動地址增加
//   sendcommand(0x88); //打開板子上顯示元件
//   for(int i=0;i<8;i++){ //把所有七段顯示器歸0
//     setSegNum(0xC0+i*2,0x00);
//   }
//   randomSeed(analogRead(0));
//   //setSegNum(0xC0,0x50);
// }
// void setSegNum(byte seg_address,byte pattern){
//   digitalWrite(stb,LOW);
//   sendByte(seg_address);//顯示位置
//   sendByte(pattern);//顯示圖形
//   digitalWrite(stb,HIGH);
// }
// void sendByte(byte data){
//   for(byte i=0;i<8;i++){//會連續傳 8bits 訊號
//     digitalWrite(clk,LOW); //當clock為HIGH->LOW的時候為輸出訊號
//     digitalWrite(dio,(data & 1 ? HIGH:LOW)); //根據 data 中最右邊的一位來決定在 dataPin 上輸出 HIGH 或 LOW
//     data>>=1; //往右推一位
//     digitalWrite(clk,HIGH); //當clock為LOW->HIGH的時候為接收訊號
//   }
// }
// void sendcommand(byte cmd){ //初始設定要設定好
//   digitalWrite(stb,LOW);//拉下來表示開始接收訊號
//   sendByte(cmd); //發送指令
//   digitalWrite(stb,HIGH);//拉上來表示停止接收訊號
// }


// byte get_byte(){
//   byte data=0x00;
//   pinMode(dio,INPUT);
//   for(int i=0;i<8;i++){
//     digitalWrite(clk,LOW);
//     if(digitalRead(dio)){
//       data |=(0x01<<i); // 讀取資料
//     }
//     digitalWrite(clk,HIGH);
//   }
//   pinMode(dio,OUTPUT);
//   // Serial.print("data: ");
//   // Serial.println(data,BIN);
//   return data;
// }
// byte get_button(){ //老師教的第一種做法-取得按鍵狀態
//   byte keys=0x00;
//   digitalWrite(stb,LOW);
//   sendByte(0x42); //讀鍵盤數據：自動地址增加
//   for(int i=0;i<4;i++){
//     byte tmp=get_byte();
//     keys |=(tmp<<i); // 讀取按鍵狀態
//   }
//   digitalWrite(stb,HIGH);
//   Serial.print("key binary: ");
//   Serial.println(keys,BIN); //印出按下按鍵所在位置
//   return keys;
// }
// byte get_button_debounce(){
//   byte btn_state;
//   byte pre_btn_state=get_button();
//   for(int i=0;i<debounceDelay;i++){
//     btn_state=get_button();
//     if(btn_state!=pre_btn_state){
//       i=0;
//       pre_btn_state=btn_state;
//     }
//   }
//   return btn_state;
// }
// // void loop() {
// //   // put your main code here, to run repeatedly:
// //   static int count=0;
// //   static byte pre_button_state=0x00;
// //   int address=random(0,6);
// //   static byte button_state;
// //   for(int i=0;i<interval;i++){
// //     setSegNum(0xc0+2*address,0x7f);
// //     button_state=get_button_debounce();
// //     if(button_state!=0x00){
// //       for(int i=0;i<8;i++){
// //         if(!(pre_button_state & (1<<i)) && button_state & (1<<i)){
// //           count++;
// //         }
// //       }
// //       break;
// //     }
// //     delay(1);
// //   }
// //   setSegNum(0xc0+2*address,0x00);
// //   delay(500);
  
// //   pre_button_state=button_state;
// //   count%=100;
// //   setSegNum(0xcc,count/10);
// //   setSegNum(0xce,count%10);
// // }

// void loop() {
//   // put your main code here, to run repeatedly:
  
//   static int count=0;
//   static unsigned long preMillis=0;
//   byte btn_state=get_button_debounce();
//   static byte pre_btn_state=0x00;
  
//   if(pre_btn_state==0x00 && btn_state!=0x00){
//     for(int i=0;i<6;i++){
//       if(!(pre_btn_state & (1<<i)) && (btn_state & (1<<i)) && i==address){//上一次這個按鈕沒按但這次按
//         count++;
//       }
//     }
//   }
//   unsigned long curMillis=millis();
//   setSegNum(0xc0+2*address,0x7f);
//   if(curMillis-preMillis>=interval){
//     preMillis=curMillis;
//     setSegNum(0xc0+2*address,0x00);

//     address=random(0,6);
//   }
//   delay(500);
//   count%=100;
//   setSegNum(0xcc,num[count/10]);
//   setSegNum(0xce,num[count%10]);
//   pre_btn_state=btn_state;
// }
const int stb = 8;
const int clk = 7;
const int dio = 6;
const int debounceDelay=20;
int num[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F}; // 數字0-9的七段顯示器字形

void setup() {
  Serial.begin(9600);
  pinMode(dio, OUTPUT);
  pinMode(clk, OUTPUT);
  pinMode(stb, OUTPUT);
  digitalWrite(stb, HIGH);
  digitalWrite(clk, HIGH);
  sendcommand(0x40); // 寫數據到暫存器：自動地址增加
  sendcommand(0x88); // 打開板子上顯示元件
  for (int i = 0; i < 8; i++) { // 把所有七段顯示器歸0
    setSegNum(0xC0 + i * 2, 0x00);
  }
  randomSeed(analogRead(0));
}

int count = 0;
bool hasScored = false; // 新增變數，確保每隻地鼠只加一次分數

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

int rdm;
void loop() {
  static unsigned long previousMillis = 0;
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= 2000) { // 大於2000ms
    previousMillis = currentMillis; // 更新時間
    rdm = random(6);  // 0-5
    setSegNum(0xC0 + 2 * rdm, 0x7F); // 顯示地鼠
    hasScored = false; // 當地鼠重新出現時，重置為未加分
  }

  byte hit = get_button(); // 取得按鍵狀態
  if (hit && !hasScored) { // 如果按鍵被按下且尚未加分
    check(0xC0 + 2 * rdm, hit); // 檢查按鍵是否對應地鼠位置
  }

  Serial.print("mouse: ");
  Serial.println(0xC0 + 2 * rdm, BIN); // 印出地鼠出現位置
  count %= 100; // 確保分數不超過100
  setSegNum(0xCC, num[count / 10]); // 十位數顯示
  setSegNum(0xCE, num[count % 10]); // 個位數顯示
  delay(400);
  setSegNum(0xC0 + 2 * rdm, 0x00); // 清除顯示
}

void check(byte mouse, byte hit) {
  for (int i = 0; i < 8; i++) { // 檢查八個位置
    byte rec = 0x01 << i; // 取得對應位置的按鍵狀態
    if ((rec & hit) && (mouse == 0xC0 + 2 * i)) { // 判斷是否擊中地鼠
      count++; // 擊中地鼠加分
      hasScored = true; // 設置為已加分，防止重複加分
      
      break;
    }
    if (i == 7 && (rec & hit)) { // 若按下重置按鍵（最右鍵）
      reset(); // 重置遊戲
      break;
    }
  }
  delay(1);
}

void reset() {
  sendcommand(0x40); // 寫數據到暫存器：自動地址增加
  digitalWrite(stb, LOW);
  for (int i = 0; i < 8; i++) { // 把所有七段顯示器歸0
    setSegNum(0xC0 + i * 2, 0x00);
  }
  count = 0; // 重置分數
  hasScored = false; // 重置加分狀態
  digitalWrite(stb, HIGH);
  delay(2000);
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
  Serial.print("key binary: ");
  Serial.println(keys, BIN); // 印出按下按鍵所在位置
  return keys;
}
