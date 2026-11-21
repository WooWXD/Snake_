# Snake_
貪吃蛇 OOP
Snake 一個 class
apple 一個 class
map 一個 class
做成 linux 系統上可以運行的版本

## 你要做的:
加入難度系統 Easy, Normal, Hard, Impossible
難度分級核心在貪食蛇的移動速度
加入加速系統 : 移動速度隨著單局的遊玩時間增加而增加，不同難度有不同的上限，Impossible 沒有移動速度上限
適當呈現 物件導向的三大特性 : 封裝、繼承與多型

## 檔案結構
| 檔案 | 內容 |
| --- | --- |
| `game_object.h` | `GameObject`：可繪製物件的抽象介面（純虛擬 `draw()`） |
| `snake.h / snake.cpp` | `Snake : GameObject`：身體座標（deque）、方向、移動 / 成長、自撞判斷、繪製 |
| `apple.h / apple.cpp` | `Apple : GameObject`：位置、在空格隨機重生、繪製 |
| `map.h / map.cpp` | `Map`：格子數與大小、邊界（撞牆）判斷、背景繪製 |
| `difficulty.h / difficulty.cpp` | `Difficulty` 繼承體系：四種難度與加速公式 |
| `game.h / game.cpp` | `Game`：狀態機（選單 / 遊戲中 / 結束）、輸入、更新、繪製、HUD |
| `main.cpp` | 建立 `Game` 並執行 |

使用 [SFML 3](https://www.sfml-dev.org/)。

## 難度與加速系統
移動速度（格 / 秒）＝ 起始速度 ＋ 加速度 × 本局遊玩秒數，到達上限後就不再加快。

| 難度 | 起始速度 | 加速度（每秒） | 速度上限 |
| --- | --- | --- | --- |
| Easy | 5 | +0.05 | 9 |
| Normal | 7 | +0.08 | 13 |
| Hard | 10 | +0.12 | 18 |
| Impossible | 14 | +0.20 | **無上限** |

數值集中在 `difficulty.cpp`，要調整平衡改那裡就好。

## 物件導向三大特性
**封裝**
- 各類別的資料都是 `private`（蛇身、方向、難度參數、遊戲狀態），外部只能透過公開的成員函式操作。
- `Game` 對外只開放 `run()`。

**繼承**
```
Difficulty（抽象）          speed = base + accel × t
 ├── CappedDifficulty       覆寫 speed_at()，套上 max_speed
 │    ├── EasyDifficulty
 │    ├── NormalDifficulty
 │    └── HardDifficulty
 └── ImpossibleDifficulty   直接沿用基底公式 → 沒有上限

GameObject（抽象）
 ├── Snake
 └── Apple
```

**多型**
- `Game` 只持有 `const Difficulty&`，呼叫虛擬函式 `speed_at()`、`name()`、`color()`、`max_speed()` 時，會自動執行所選難度的版本。有沒有速度上限，由子類別決定，`Game` 不需要任何 `if (difficulty == ...)` 判斷。
- 繪製時用 `const GameObject*` 陣列統一呼叫 `draw()`，蛇和蘋果各自決定怎麼畫。

## 操作
| 畫面 | 按鍵 |
| --- | --- |
| 選單 | ↑ / ↓（W / S）選難度，Enter / Space 開始，1–4 直接開始，Esc 離開 |
| 遊戲中 | 方向鍵 / WASD 移動，Esc 回選單 |
| 結束 | R / Enter 同難度重來，M / Esc 回選單 |

畫面上方的 HUD 會顯示難度、分數、目前速度與遊玩時間。撞牆或撞到自己就結束；蛇填滿整張地圖則獲勝。

文字使用系統字型（Linux 預設找 DejaVu Sans / Liberation Sans / Noto Sans），也可以自己放一個 `assets/font.ttf`。找不到字型時，畫面上不會顯示文字，但資訊仍會顯示在視窗標題列。

## 在 Linux 上編譯執行

### 方法一：CMake（推薦）
系統有 SFML 3 就直接用；沒有的話（例如 Ubuntu 22.04/24.04 只有 SFML 2.x）會自動下載 SFML 3 原始碼一起編譯。

先裝 SFML 需要的套件（Ubuntu / Debian）：
```bash
sudo apt install build-essential cmake git libx11-dev libxrandr-dev libxcursor-dev libxi-dev libudev-dev libfreetype-dev libgl1-mesa-dev fonts-dejavu-core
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
