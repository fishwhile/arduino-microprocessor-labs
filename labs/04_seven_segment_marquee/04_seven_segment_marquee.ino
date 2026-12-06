byte pattern[2][12]={{0x50,0x58,0x18,0x08,0x00,0x40,0x60,0x61,0x21,0x01,0x00,0x40},{0x40,0x00,0x08,0x0C,0x4C,0x44,0x40,0x00,0x01,0x03,0x43,0x42}};
int strobePin=8;
int clockPin=7;
int dataPin=6;

void sendByte(byte data){
  for(int i=0;i<8;i++){//會連續傳 8bits 訊號
    digitalWrite(clockPin,LOW); //當clock為HIGH->LOW的時候為輸出訊號
    digitalWrite(dataPin,(data & 1 ? HIGH:LOW)); //根據 data 中最右邊的一位來決定在 dataPin 上輸出 HIGH 或 LOW
    data>>=1; //往右推一位
    digitalWrite(clockPin,HIGH); //當clock為LOW->HIGH的時候為接收訊號
  }
}

void setSegNum(byte seg_address,byte pattern){
  digitalWrite(strobePin,LOW);
  sendByte(seg_address);//顯示位置
  sendByte(pattern);//顯示圖形
  digitalWrite(strobePin,HIGH);
}

void sendCommand(byte cmd){ //初始設定要設定好
  digitalWrite(strobePin,LOW);//拉下來表示開始接收訊號
  sendByte(cmd); //發送指令
  digitalWrite(strobePin,HIGH);//拉上來表示停止接收訊號
}

int count=0;
void setup() {
  // put your setup code here, to run once:
  pinMode(dataPin,OUTPUT);
  pinMode(clockPin,OUTPUT);
  pinMode(strobePin,OUTPUT);
  digitalWrite(strobePin,HIGH);
  digitalWrite(clockPin,HIGH);
  sendCommand(0x40); //寫入數據
  sendCommand(0x88); //打開元件
  //setSegNum(0xC0,0x12); //test
  for(int i=0;i<8;i++){ //把所有七段顯示器歸0
    setSegNum(0xC0+i*2,0x00);
  }
  Serial.begin(9600);
}
void loop() {
  //put your main code here, to run repeatedly:
  for(int i=0;i<12;i++){
    setSegNum(0xC0,pattern[0][i]);//顯示在第一個七段顯示器
    setSegNum(0xC2,pattern[1][i]);//顯示在第二個七段顯示器
    delay(500); //看得更清楚
    Serial.println("check"); //每執行一次就印出一次
  }
}
