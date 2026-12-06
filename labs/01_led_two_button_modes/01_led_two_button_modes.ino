const int btnA = 6; // 按鍵A接腳位6
const int btnB = 7; // 按鍵B接腳位7
const int led = 9;  // LED接腳位9

void setup() {
  pinMode(btnA, INPUT_PULLUP);  // 使用內建上拉電阻
  pinMode(btnB, INPUT_PULLUP);  // 使用內建上拉電阻
  pinMode(led, OUTPUT);         // LED 設定為輸出
  Serial.begin(9600);           // 傳輸頻率，方便除錯
}

void loop() {
  bool aPressed = (digitalRead(btnA) == LOW);  // A鍵被按下（LOW表示按下）
  bool bPressed = (digitalRead(btnB) == LOW);  // B鍵被按下（LOW表示按下）
  if (aPressed && bPressed) {
    // 同時按下 A 和 B 鍵，LED以固定頻率閃爍
    if (wasAFirstPressed()) {
      // 先按下 A 鍵，再按下 B 鍵，LED 隨機閃爍
      int randomInterval = random(100, 1000); // 隨機頻率閃爍，100到1000ms之間
      Serial.println(randomInterval);
      blinkLED(randomInterval);
    } else {
      // 同時按下 A 和 B 鍵，LED 以固定頻率閃爍
      blinkLED(500); // 500ms固定頻率閃爍
    }
  } else if (aPressed) {
    // 只按下 A 鍵，LED 恆亮
    digitalWrite(led, HIGH);
  } else if (bPressed) {
    // 只按下 B 鍵，LED 恆暗
    digitalWrite(led, LOW);
  }
}

// LED閃爍更新
void blinkLED(int interval) {
  static unsigned long previousMillis = 0;    // 上一次更新LED的時間
  unsigned long currentMillis = millis();     // 獲取現在時間

  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;           // 更新上一次的時間
    digitalWrite(led, !digitalRead(led));     // 切換LED狀態（亮或暗）
  }
}

// 判斷是否是先按下 A 鍵，再按 B 鍵，或者同時按下 A 和 B 鍵
bool wasAFirstPressed() {
  static unsigned long firstPressTime = 0;  // 用來記錄A鍵按下的時間
  static bool aPressedFirst = false;        // 用來記錄A鍵是否先按下
  unsigned long currentMillis = millis();   // 獲取現在時間
  if (digitalRead(btnA) == LOW && !aPressedFirst) {
    aPressedFirst = true;                  // A鍵先被按下
    firstPressTime = currentMillis;        // 記錄按下A鍵的時間
  }
  // 如果 A 和 B 幾乎同時被按下，且按下兩個按鈕的差值小於誤差時間200ms
  if (aPressedFirst && digitalRead(btnB) == LOW && (currentMillis - firstPressTime < 200)) {
    return false;  // 視為同時按下 A 和 B 鍵
  }
  // 如果 A 鍵先被按下，並且 B 鍵稍後按下，且按下兩個按鈕的差值大於誤差時間200ms，返回 true
  if (aPressedFirst && digitalRead(btnB) == LOW && (currentMillis - firstPressTime >= 200)) {
    aPressedFirst = false;  // 重置狀態
    return true;            // 視為 A 先按下
  }
  return false;
}
