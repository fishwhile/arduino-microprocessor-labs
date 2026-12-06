const int btnA=6; //讀入botton A 
const int btnB=7; //讀入botton B
const int led=9;  // 使用PWM的針腳
int brightness=128;  // 亮度初始值為50% (範圍0-255)
int frequency=500;  // 閃爍頻率初始值500 (毫秒)
int count;
void setup(){
  pinMode(btnA,INPUT_PULLUP); // 按鍵使用內部上拉電阻
  pinMode(btnB,INPUT_PULLUP);
  pinMode(led,OUTPUT);
  Serial.begin(9600);
}
void loop(){ 
  //brightness
  if(digitalRead(btnA)==LOW){  //有讀到按下(上拉電阻按下是LOW)
      count=1;
      Serial.println("check A"); //方便檢查
      int times=1;
      while(times<=5){
        delay(200); //防止重複偵測
        if(digitalRead(btnA)==LOW){ //有偵測到按下
          Serial.println("check A"); //方便檢查
          count++; //按下次數統計加一
        }
        times++;
      }
      if(count==1){
        brightness=(brightness+25>255)?255:brightness+25;
      }else if(count==2){
        brightness=(brightness-25<0)?0:brightness-25;
      }else{ //長按
        brightness=255;
      }
  }
  //frequency
  if(digitalRead(btnB)==LOW){  //有讀到按下(上拉電阻按下是LOW)
    count=1;
      Serial.println("check B");
      int times=1;
      while(times<=5){
        delay(200);
        if(digitalRead(btnB)==LOW){
          Serial.println("check B");
          count++;
        }
        times++;
      }
      if(count==1){
        frequency=(frequency+50>1000)?1000:frequency+50; //控制範圍在1000內
      }else if(count==2){
        frequency=(frequency-50<0)?0:frequency-50; //控制範圍在大於0
      }else{
        frequency=0; //長按恆亮
      }
  }
  //寫入
  analogWrite(led,brightness);
  Serial.println(brightness); //方便除錯
  Serial.println(frequency);  //方便除錯
  analogWrite(led,0);
  delay(frequency);
  analogWrite(led,brightness);
  delay(frequency);
}




