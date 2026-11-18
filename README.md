# Snake_
貪吃蛇 OOP
Snake 一個 class
apple 一個 class
map 一個 class
做成 linux 系統上可以運行的版本

## 檔案結構
| 檔案 | 內容 |
| --- | --- |
| `snake.h / snake.cpp` | `Snake`：身體座標（deque）、方向、移動 / 成長、自撞判斷、繪製 |
| `apple.h / apple.cpp` | `Apple`：位置、在空格隨機重生、繪製 |
| `map.h / map.cpp` | `Map`：格子數與大小、邊界（撞牆）判斷、背景繪製 |
| `main.cpp` | 視窗、輸入、遊戲迴圈、計分 |

使用 [SFML 3](https://www.sfml-dev.org/)。

## 操作
- 方向鍵 / WASD：移動
- R 或 Space：遊戲結束後重新開始
- Esc：離開

分數顯示在視窗標題列；每吃一顆蘋果蛇會變長、速度會變快。撞牆或撞到自己就結束。

## 在 Linux 上編譯執行

### 方法一：CMake（推薦）
系統有 SFML 3 就直接用；沒有的話（例如 Ubuntu 22.04/24.04 只有 SFML 2.x）會自動下載 SFML 3 原始碼一起編譯。

先裝 SFML 需要的套件（Ubuntu / Debian）：
```bash
sudo apt install build-essential cmake git libx11-dev libxrandr-dev libxcursor-dev libxi-dev libudev-dev libfreetype-dev libgl1-mesa-dev
```
編譯並執行：
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/snake
```

### 方法二：Makefile
系統已經安裝 SFML 3（例如 Arch：`sudo pacman -S sfml`）時：
```bash
make
./snake
```
