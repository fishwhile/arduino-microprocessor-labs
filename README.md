# Arduino 微處理機實驗與期末專題

彰化師範大學資工系「微處理機技術」課程的實作紀錄。以 **Arduino UNO R3** 與 **C/C++** 撰寫，內容包括 GPIO 數位輸入、PWM、非阻塞計時（`millis()`）、以位元操作自行實作七段顯示器模組的串列傳輸協定，以及 ILI9341 TFT LCD（SPI）的應用。

| 實驗 | 重點 |
|---|---|
| [01 兩按鍵控制 LED 模式](labs/01_led_two_button_modes) | 按鍵組合與按壓順序判斷、`millis()` 非阻塞閃爍、隨機頻率 |
| [02 按鍵控制 LED 亮度與閃爍頻率](labs/02_led_pwm_brightness_blink) | PWM 調光，單擊、雙擊、長按三種按鍵事件判斷 |
| [03 單顆七段顯示器跑馬燈](labs/03_seven_segment_single) | 以 STB / CLK / DIO 三線自行實作逐位元傳輸（bit-banging） |
| [04 多顆七段顯示器跑馬燈](labs/04_seven_segment_marquee) | 指定位址寫入多位數顯示 |
| [05 打地鼠遊戲](labs/05_whack_a_mole) | 七段顯示器加按鍵模組、隨機地鼠位置、計分與重置 |
| [期末專題：四合一遊戲機](final-project) | TFT LCD、七段顯示器按鍵、蜂鳴器整合；我負責音樂記憶遊戲 |

每個實驗資料夾裡都有 `.ino` 程式與實驗報告 `report.pdf`，報告內含電路接線說明。

<p>
  <img src="docs/media/01_led_two_button_modes.gif" width="240" alt="兩按鍵控制 LED 模式">
  <img src="docs/media/02_led_pwm_brightness_blink.gif" width="240" alt="按鍵控制 LED 亮度與閃爍">
</p>

## 實驗內容

### 01 兩按鍵控制 LED 模式
依按鍵組合與按壓順序切換 LED 行為：按 A 恆亮、按 B 熄滅、A 與 B 同時按下時以固定頻率閃爍；先按住 A 再按 B，則以 100–1000 ms 的隨機頻率閃爍。閃爍以 `millis()` 計時，不用 `delay()` 阻塞主迴圈，讓程式在閃爍期間仍能即時讀取按鍵。

### 02 按鍵控制 LED 亮度與閃爍頻率
以 `analogWrite()` 的 PWM 輸出調整 LED 亮度。同一顆按鍵區分三種事件：單擊增加、快速連按兩次減少、長按直接設為最大值或恆亮。按鍵使用內建上拉電阻，並處理彈跳（debounce）。

### 03–04 七段顯示器跑馬燈
不使用現成函式庫，依模組的通訊時序自己寫傳輸函式：拉低 STB 開始傳輸，在每個 CLK 週期由 DIO 逐位元送出資料，先送顯示位址、再送字形資料，控制指定位數顯示指定圖案。

### 05 打地鼠遊戲
左側六個七段顯示器各代表一個地洞，以 `random()` 隨機決定地鼠出現的位置。玩家按下對應按鍵即擊中並加分，另有一顆按鍵可重置遊戲。

## 期末專題：四合一遊戲機（4 人小組）

以 ILI9341 TFT LCD 為主畫面，七段顯示器模組的 8 顆按鍵當控制器，搭配蜂鳴器音效，整合打方塊、音樂記憶、貪食蛇、Flappy Bird 四款遊戲與主選單。

- **我負責：音樂記憶遊戲**（[`final-project/music_memory_game`](final-project/music_memory_game)）
  - 從《小蜜蜂》旋律中隨機擷取片段，用蜂鳴器播放，玩家再以 7 顆按鍵（Do–Si）重現旋律
  - 每次按鍵時，蜂鳴器即時發出對應音高，LCD 同步顯示對應的鋼琴鍵按下動畫
  - 答對顯示 BINGO 並提高難度（片段變長），答錯扣一條命；成功 5 次過關、失敗 3 次結束
  - 另外負責統整企劃書（[`proposal.pdf`](final-project/proposal.pdf)）
- **整合版**（[`final-project/game_console`](final-project/game_console)）：由組員羅章弘把四款遊戲合併成一支程式，以狀態機（`switch(state)`）切換選單與各遊戲。UNO 只有 2 KB SRAM，他把貪食蛇改用每格 3 bits 的固定網格儲存，並用 `F()` 把字串放進 Flash，才讓四款遊戲塞得進同一塊板子。

分工：羅章弘（打方塊、選單與整合）、許靜諭（音樂記憶遊戲、企劃書）、郭品辰（Flappy Bird、影片）、周俞彤（貪食蛇、簡報）

## 硬體

- Arduino UNO R3
- 七段顯示器加按鍵模組（8 位數、8 顆按鍵，STB / CLK / DIO 三線控制）
- 2.8 吋 ILI9341 TFT LCD（SPI）
- 蜂鳴器、LED、按鍵、麵包板

## 執行方式

1. 以 Arduino IDE 開啟各資料夾中的 `.ino`
2. 期末專題需要先安裝 `Adafruit GFX` 與 `Adafruit ILI9341` 函式庫
3. 開發板選擇 Arduino UNO，依各實驗報告的接線說明接好電路後上傳
