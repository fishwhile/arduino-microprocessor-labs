#include "Adafruit_ILI9341.h"
#include <stdint.h>
// Grid.h
#ifndef GRID_H
#define GRID_H

#define GRID_SIZE 21
#define BITS_PER_BLOCK 3
#define BIT_MASK 0x07  // 0000 0111, 用於擷取 3 位

class Grid {
private:
  // 計算所需的總位元組數 : 166
  static const int totalBytes = (GRID_SIZE*GRID_SIZE*BITS_PER_BLOCK + 7) / 8;  // 向上取整至完整位元組
  uint8_t grid[totalBytes];

public:
  Grid() {
    reset();
  }

  void reset(){
    memset(grid, 0, totalBytes);  // 初始化網格數組為 0
  }

  void setBlockState(int8_t x, int8_t y, uint8_t state) {
    int index = x * GRID_SIZE + y;
    int bitPos = index * BITS_PER_BLOCK;
    int byteIndex = bitPos / 8;
    int bitOffset = bitPos % 8;

    // 先清除現有的位
    grid[byteIndex] &= ~(BIT_MASK << bitOffset);
    if (bitOffset > 5) {  // 跨位元組
      grid[byteIndex + 1] &= ~(BIT_MASK >> (8 - bitOffset));
    }

    // 設定新的狀態
    grid[byteIndex] |= (state << bitOffset);
    if (bitOffset > 5) {  // 跨位元組
      grid[byteIndex + 1] |= (state >> (8 - bitOffset));
    }
  }

  uint8_t getBlockState(int8_t x, int8_t y) {
    int index = x * GRID_SIZE + y;
    int bitPos = index * BITS_PER_BLOCK;
    int byteIndex = bitPos / 8;
    int bitOffset = bitPos % 8;

    uint8_t state = (grid[byteIndex] >> bitOffset) & BIT_MASK;
    if (bitOffset > 5) {  // 跨位元組
      state |= (grid[byteIndex + 1] << (8 - bitOffset)) & BIT_MASK;
    }

    return state;
  }
};

class Game {
public:
  int x, y;
  int width, height;
  int colour;
  String name;

  // default constructor
  Game(){}
  Game(int xpos, int ypos, int bwidth, int bheight, int bcol, String Gname){
    x = xpos;
    y = ypos;
    width = bwidth;
    height = bheight;
    colour = bcol;
    name = Gname;
  }

  void drawGame(Adafruit_ILI9341 &tft){
    tft.fillRect(x, y, width, height, colour);
  }
  void drawName(Adafruit_ILI9341 &tft){
    tft.setCursor(x, y+height+2);
    tft.setTextSize(1);
    tft.setTextColor(ILI9341_WHITE);
    tft.print(name);
  }
  
};
Game games[2][2];
#endif // GRID_H
