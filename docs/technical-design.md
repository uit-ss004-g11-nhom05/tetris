- [Technical Design](#technical-design)
  - [1. Project Structure](#1-project-structure)
    - [Source Files](#source-files)
    - [Tests](#tests)
    - [Platform](#platform)
  - [2. Module Design](#2-module-design)
    - [2.1. Block Module](#21-block-module)
    - [2.2. Board Module](#22-board-module)
    - [2.3. Renderer Module](#23-renderer-module)
    - [2.4. Game Module](#24-game-module)
    - [2.5. GameStats Module](#25-gamestats-module)
    - [2.6. HighScores Module](#26-highscores-module)
    - [2.7. Audio Module](#27-audio-module)
  - [3. Class Responsibilities](#3-class-responsibilities)
    - [3.1. Block](#31-block)
    - [3.2. OBlock](#32-oblock)
    - [3.3. Board](#33-board)
    - [3.4. Renderer](#34-renderer)
    - [3.5. Game](#35-game)
    - [3.6. GameStats](#36-gamestats)
    - [3.7. HighScores](#37-highscores)
    - [3.8. Audio](#38-audio)
  - [4. Class Diagram](#4-class-diagram)
    - [Relationships](#relationships)
  - [5. OOP Principles](#5-oop-principles)


# Technical Design

## 1. Project Structure

```text
tetris/
├── docs/
│   ├── build.md
│   └── technical-design.md
├── tests/
│   ├── mini_test.h
│   ├── test_game_stats.cpp
│   ├── test_board.cpp
│   └── test_block.cpp
├── src/
│   ├── Block.h
│   ├── Block.cpp
│   ├── Board.h
│   ├── Board.cpp
│   ├── Renderer.h
│   ├── Renderer.cpp
│   ├── GameStats.h
│   ├── GameStats.cpp
│   ├── HighScores.h
│   ├── HighScores.cpp
│   ├── Audio.h
│   ├── Audio.cpp
│   ├── Game.h
│   ├── Game.cpp
│   └── main.cpp
├── CONTRIBUTING.md
└── README.md
```

### Source Files

| File | Description |
|---|---|
| `main.cpp` | Entry point của chương trình. Khởi tạo bộ sinh số ngẫu nhiên, tạo đối tượng `Game` và gọi `run()`. |
| `Block.h` | Khai báo lớp `Block`, lớp dẫn xuất `OBlock` và các thành phần liên quan đến khối Tetromino. |
| `Block.cpp` | Cài đặt constructor, phương thức xoay và lấy hình dạng khối. |
| `Board.h` | Khai báo lớp `Board` và các thao tác trên bàn chơi. |
| `Board.cpp` | Cài đặt khởi tạo và reset bàn chơi, kiểm tra vị trí hợp lệ, đặt khối, xóa dòng và truy cập trạng thái các ô. |
| `Renderer.h` | Khai báo lớp `Renderer` và các phương thức hiển thị. |
| `Renderer.cpp` | Cài đặt việc dựng và hiển thị khung hình (bàn chơi, khối đang rơi, bảng thông tin) và các màn hình mở đầu, kết thúc, hỏi chơi lại. |
| `GameStats.h` | Khai báo lớp `GameStats` lưu điểm, số dòng đã xoá và level. |
| `GameStats.cpp` | Cài đặt quy tắc tính điểm, lên level, tốc độ rơi và reset. |
| `HighScores.h` | Khai báo lớp `HighScores` và `ScoreEntry` (tên, điểm). |
| `HighScores.cpp` | Đọc, sắp xếp, cắt top 5 và ghi điểm cao vào `highscore.txt`. |
| `Audio.h` | Khai báo lớp `Audio` với các hàm tĩnh phát âm thanh theo sự kiện game. |
| `Audio.cpp` | Cài đặt âm thanh bằng `Beep()`, phát trên luồng riêng để không chặn game. |
| `Game.h` | Khai báo lớp `Game`, quản lý trạng thái và các thao tác điều phối gameplay. |
| `Game.cpp` | Cài đặt factory tạo khối, xử lý đầu vào, vòng lặp gameplay và vòng lặp nhiều ván. |

### Tests

Unit test kiểm tra phần logic thuần túy (`Board`, `Block`, `GameStats`). Mỗi file test là một chương trình riêng, dùng macro `CHECK` trong `mini_test.h`. Cách build và chạy xem `docs/build.md`.

| File | Description |
|---|---|
| `mini_test.h` | Macro `CHECK`, `CHECK_FALSE` và bộ đếm số kiểm tra sai. |
| `test_game_stats.cpp` | Kiểm tra tính điểm, lên level, thời gian rơi và `reset()`. |
| `test_board.cpp` | Kiểm tra vị trí hợp lệ, đặt khối, xoá dòng và `reset()`. |
| `test_block.cpp` | Kiểm tra xoay khối. |

### Platform

Chương trình chạy trên **Windows**: `Renderer.cpp` sử dụng `<windows.h>` để ghi khung hình lên console bằng `WriteConsoleOutputA`, trong khi `Game.cpp` sử dụng `<conio.h>` để đọc phím không chặn (`kbhit()`, `getch()`).

`Audio.cpp` dùng `Beep()` và `CreateThread` của `<windows.h>`. Trên nền tảng khác, các hàm `Audio` không làm gì.

Unit test không dùng `<windows.h>` nên biên dịch và chạy được cả trên Linux bằng `g++` thường.

## 2. Module Design

Chương trình được tổ chức thành bảy module chính: `Block`, `Board`, `Renderer`, `GameStats`, `HighScores`, `Audio` và `Game`.

### 2.1. Block Module

Quản lý dữ liệu và hành vi của các khối Tetromino.

**Block**
- Lưu hình dạng khối trong ma trận `shape[4][4]`.
- Cung cấp phương thức ảo `rotate()` để xoay khối 90 độ theo chiều kim đồng hồ.
- Kiểm tra vị trí sau khi xoay thông qua `Board::isValidPlacement()` trước khi cập nhật hình dạng.
- Cung cấp `getShape()` để các thành phần khác truy cập hình dạng khối dưới dạng chỉ đọc.

**OBlock**
- Kế thừa `Block` và dùng lại constructor của lớp cơ sở (`using Block::Block;`).
- Override `rotate()` thành hàm không làm gì vì hình dạng khối O không thay đổi sau khi xoay 90 độ.

Sáu loại Tetromino còn lại (I, T, S, Z, J, L) dùng trực tiếp `Block` vì chúng chia sẻ cùng một thuật toán xoay. Chỉ loại khối có hành vi xoay khác biệt mới cần lớp dẫn xuất riêng.

### 2.2. Board Module

Quản lý dữ liệu bàn chơi và các thao tác liên quan đến lưới trò chơi.

Các chức năng chính:
- Khởi tạo bàn chơi và đường biên.
- Kiểm tra vị trí đặt khối có hợp lệ hay không.
- Đặt khối cố định lên bàn chơi.
- Xóa các dòng đã hoàn thành.
- Cung cấp quyền truy cập chỉ đọc vào trạng thái các ô thông qua `cellAt()`.
- Đưa bàn chơi về trạng thái ban đầu bằng `reset()` để chơi ván mới.

`Board` không sở hữu khối hiện tại và không đảm nhiệm việc hiển thị. Nó nhận tham chiếu đến `Block` khi cần kiểm tra vị trí hoặc đặt khối lên bàn chơi.

### 2.3. Renderer Module

Đảm nhiệm việc dựng và hiển thị khung hình của trò chơi trên console.

Các chức năng chính:
- Đọc trạng thái hiện tại của `Board` để tạo buffer hiển thị.
- Vẽ khối đang rơi lên buffer mà không thay đổi trạng thái bàn chơi.
- Dựng toàn bộ khung hình trước khi xuất ra console.
- Vẽ bảng thông tin (điểm, level, số dòng, phím điều khiển, khối tiếp theo ở ô NEXT) bên phải bàn chơi.
- Tô mỗi loại khối một màu nền riêng (I xanh lơ, O vàng, T tím, S xanh lá, Z đỏ, J xanh dương, L vàng đậm); màu nằm sẵn trong từng ô của buffer (thuộc tính `Attributes` của `CHAR_INFO`).
- Dựng khung hình vào back buffer `std::vector<CHAR_INFO>` (mỗi ô gồm ký tự và màu) rồi dán lên console bằng lệnh `WriteConsoleOutputA` (double buffering). Vùng ghi luôn bắt đầu từ dòng 0 vì màn hình được xoá trước mỗi ván. Sau mỗi khung hình, con trỏ được đặt ngay dưới bàn chơi để không đè lên bàn chơi.
- Vẽ màn hình mở đầu (bảng điểm cao, hướng dẫn chơi, lựa chọn chơi hoặc thoát), màn hình kết thúc (điểm, hỏi tên khi lọt top 5, bảng điểm cao) và lời hỏi chơi lại `[R] Replay    [Q] Quit`.
- Vẽ bảng thông tin (điểm, level, số dòng, phím điều khiển, khối tiếp theo ở ô NEXT, trạng thái tạm dừng) bên phải bàn chơi.

`Renderer` nhận tham chiếu đến `Board`, khối đang rơi, khối tiếp theo, `GameStats` cùng tọa độ của khối đang rơi. Nó chỉ đọc trạng thái của các đối tượng này và không trực tiếp thay đổi dữ liệu của chúng.

### 2.4. Game Module

Điều phối quá trình chơi và quản lý trạng thái gameplay.

Các chức năng chính:
- Sở hữu một đối tượng `Board`, một đối tượng `Renderer`, một đối tượng `GameStats` và một đối tượng `HighScores`.
- Quản lý khối hiện tại và khối tiếp theo bằng `std::unique_ptr<Block>`.
- Tạo khối mới thông qua factory function `createBlock()`.
- Tạm dừng / tiếp tục game bằng phím `P`: khi `paused` bật, bỏ qua các phím điều khiển và không cho khối rơi.
- Xử lý thao tác điều khiển của người chơi: phím chữ không phân biệt hoa thường, phím mũi tên được quy về phím chữ tương ứng.
- Điều khiển vòng lặp gameplay; tốc độ rơi lấy từ `GameStats`.
- Đặt khối xuống bàn chơi, đưa khối tiếp theo vào chơi và tạo ngẫu nhiên khối tiếp theo mới.
- Kết thúc ván khi khối mới không còn chỗ spawn (game over): vẽ khung cuối chỉ có đống gạch, dừng ngắn rồi chuyển sang màn hình kết quả.
- Gọi `Renderer` để cập nhật khung hình.
- Gọi `Audio` khi khối di chuyển hoặc xoay, ăn hàng, game over và khi hiện màn hình mở đầu (chưa có phím tắt tiếng).
- Trước khi chơi: đọc `highscore.txt` và hiện màn hình mở đầu, người chơi chọn chơi hoặc thoát.
- Khi kết thúc ván: nếu điểm lọt top 5 thì hỏi tên, lưu lại rồi hiện bảng điểm cao; sau đó hỏi chơi lại (reset và chơi ván mới) hoặc thoát.

Factory function `createBlock()` được đặt trong anonymous namespace của `Game.cpp`, giới hạn phạm vi sử dụng trong file này. Hàm trả về `OBlock` cho loại khối O và `Block` cho các loại còn lại.

Việc sử dụng `std::unique_ptr<Block>` cho phép `Game` sở hữu độc quyền khối hiện tại. Khi khối được thay thế, đối tượng cũ tự động được giải phóng.

### 2.5. GameStats Module

Quản lý điểm số và độ khó của trò chơi.

- Xoá 1/2/3/4 dòng cùng lúc được 100/300/500/800 điểm.
- Cứ đủ 5 dòng thì lên 1 level.
- Thời gian rơi bắt đầu 500 ms, mỗi level giảm 50 ms, nhỏ nhất 100 ms.
- `reset()` đưa điểm, số dòng và level về ban đầu để chơi ván mới.

### 2.6. HighScores Module

Lưu top 5 điểm cao vào file `highscore.txt` cạnh file chạy, mỗi dòng `<điểm> <tên>` (điểm đứng trước nên tên có thể chứa khoảng trắng).

- File chưa tồn tại thì danh sách rỗng, không báo lỗi; dòng sai định dạng hoặc điểm ≤ 0 bị bỏ qua.
- Danh sách luôn sắp xếp giảm dần, bằng điểm thì người đạt trước đứng trên, chỉ giữ 5 người.
- Tên được cắt khoảng trắng hai đầu, tối đa 12 ký tự, để trống thì ghi `Player`.

### 2.7. Audio Module

Phát âm thanh cho game bằng `Beep()` của Windows, không dùng thư viện ngoài.

- `Beep()` là hàm chặn nên mỗi âm phát trên một luồng riêng (`CreateThread`), không làm đứng vòng lặp game.
- Âm di chuyển và xoay bị bỏ qua nếu đang có âm khác phát, tránh dồn âm khi giữ phím. Âm ăn hàng, game over và start luôn phát.
- Tần số lấy từ [bảng tần số](https://en.wikipedia.org/wiki/Piano_key_frequencies).

## 3. Class Responsibilities

### 3.1. Block

Lớp cơ sở đại diện cho một khối Tetromino.

| Member | Description |
|---|---|
| `shape` | Ma trận ký tự 4x4 biểu diễn hình dạng khối (`protected`). |
| `Block(initialShape)` | Khởi tạo khối từ ma trận được truyền vào. |
| `~Block()` | Destructor ảo, bảo đảm hủy đúng đối tượng khi sử dụng con trỏ lớp cơ sở. |
| `rotate(board, x, y)` | Xoay khối 90 độ theo chiều kim đồng hồ nếu vị trí mới hợp lệ. |
| `getShape()` | Trả về hình dạng hiện tại dưới dạng chỉ đọc (`const`). |

### 3.2. OBlock

Lớp dẫn xuất đại diện cho Tetromino O.

Kế thừa constructor của `Block` bằng `using Block::Block;` nên không cần định nghĩa lại constructor.

Override phương thức `rotate()` nhưng không thực hiện thay đổi hình dạng. Điều này thể hiện tính đa hình: cùng một lời gọi `rotate()` có thể có hành vi khác nhau tùy theo kiểu đối tượng thực tế.

### 3.3. Board

Lớp quản lý trạng thái bàn chơi.

| Member | Description |
|---|---|
| `cells` | Ma trận lưu trạng thái các ô trên bàn chơi (kích thước `H` x `W`). |
| `Board()` | Khởi tạo bàn chơi và đường biên. |
| `isValidPlacement()` | Kiểm tra vị trí đặt khối có hợp lệ hay không (`const`). |
| `placeBlock()` | Đặt khối lên bàn chơi. |
| `removeLines()` | Xóa các dòng đã hoàn thành và trả về số dòng được xóa. |
| `cellAt()` | Trả về giá trị của một ô trên bàn chơi mà không thay đổi trạng thái (`const`). |
| `reset()` | Đưa bàn chơi về trạng thái ban đầu. |

### 3.4. Renderer

Lớp đảm nhiệm việc dựng và hiển thị khung hình.

| Member | Description |
|---|---|
| `draw(board, block, x, y, next, stats, paused)` | Dựng và hiển thị bàn chơi có màu, khối đang rơi và bảng thông tin kèm khối tiếp theo; hiển thị `PAUSE (P)` hoặc `>> RESUME (P) <<` tùy trạng thái `paused`. |
| `drawStartScreen(scores)` | Xoá màn hình, in tên game, bảng điểm cao, hướng dẫn chơi và lời nhắc `[P] Play   [Q] Quit` (`const`). |
| `drawGameOver(score, newHighScore)` | Xoá màn hình, in điểm cuối ván và lời mời nhập tên khi lọt top 5 (`const`). |
| `drawResults(scores, saved)` | In bảng điểm cao sau khi kết thúc; nếu `saved` là `false` thì báo không lưu được file (`const`). |
| `askRestart()` | In lời nhắc `[R] Replay    [Q] Quit` và chờ phím: `R` xoá màn hình rồi trả `true` (chơi lại), `Q` trả `false` (thoát); phím khác bị bỏ qua (`const`). |

### 3.5. Game

Lớp điều phối gameplay.

| Member | Description |
|---|---|
| `board` | Đối tượng quản lý bàn chơi. |
| `renderer` | Đối tượng đảm nhiệm việc hiển thị khung hình. |
| `stats` | Điểm, số dòng, level và tốc độ rơi hiện tại. |
| `currentBlock`, `nextBlock` | Con trỏ sở hữu độc quyền đến khối hiện tại và khối tiếp theo. |
| `x`, `y` | Tọa độ của khối hiện tại. |
| `paused` | `true` khi game đang tạm dừng; bật/tắt bằng phím `P` trong `handleInput()`. |
| `gameOver` | Cờ báo ván kết thúc do khối mới không còn chỗ, để `run()` phân biệt với thoát giữa ván. |
| `spawnBlock()` | Tạo khối mới và đặt về vị trí khởi tạo; trả `false` khi khối mới không còn chỗ (game over). |
| `handleInput()` | Xử lý thao tác điều khiển của người chơi, phát âm khi khối thật sự di chuyển hoặc đổi hình. |
| `highScores` | Bảng điểm cao đọc từ `highscore.txt`. |
| `showStartScreen()` | Đọc file điểm cao, hiện màn hình mở đầu, phát âm mở đầu và chờ phím: `P` hoặc `Enter` để chơi (trả `true`), `Q` để thoát (trả `false`). |
| `showResults()` | Hiện điểm cuối ván, hỏi tên nếu lọt top 5, lưu file và hiện bảng điểm cao. |
| `play()` | Vòng lặp gameplay: đọc hết phím đang chờ mỗi 10 ms, cho khối rơi theo `getDropDelay()` và chỉ vẽ lại khi có thay đổi. Phím mũi tên (`getch()` trả `0` hoặc `224` rồi mới đến mã phím) được quy về `a` / `d` / `w` / `x`. Bấm `Q` để kết thúc. |
| `reset()` | Đưa bàn chơi, điểm, vị trí và hai khối (hiện tại, kế tiếp) về trạng thái ban đầu để chơi ván mới (`private`). |
| `run()` | Hiện màn hình mở đầu rồi lặp theo ván: chơi (`play()`), hết ván thì hiện kết quả và hỏi chơi lại. Chọn chơi lại thì `reset()`; chọn thoát, hoặc thoát giữa ván bằng `Q`, thì dừng. |

### 3.6. GameStats

Lớp lưu điểm và độ khó.

| Member | Description |
|---|---|
| `score`, `totalLines`, `level` | Điểm, tổng số dòng đã xoá và level hiện tại (`private`). |
| `addClearedLines(lines)` | Cộng điểm theo số dòng xoá cùng lúc, cập nhật tổng số dòng và level. |
| `getScore()`, `getTotalLines()`, `getLevel()` | Trả về giá trị hiện tại (`const`). |
| `getDropDelay()` | Thời gian rơi (ms) theo level: `max(100, 500 - (level - 1) * 50)`. |
| `reset()` | Đưa điểm, số dòng, level về trạng thái ban đầu. |

### 3.7. HighScores

Lớp lưu và đọc top điểm cao.

| Member | Description |
|---|---|
| `path`, `entries` | Đường dẫn file và danh sách tối đa 5 `ScoreEntry`, giảm dần theo điểm (`private`). |
| `load()` | Đọc file; không có file thì danh sách rỗng. |
| `save()` | Ghi danh sách ra file, trả về `false` nếu ghi lỗi (`const`). |
| `qualifies(score)` | Điểm > 0 và chưa đủ 5 người hoặc cao hơn người cuối bảng (`const`). |
| `add(name, score)` | Chèn đúng thứ hạng, chuẩn hoá tên và giữ tối đa 5 người. |
| `getEntries()` | Trả về danh sách hiện tại (`const`). |

### 3.8. Audio

Lớp chỉ gồm hàm tĩnh, không có trạng thái.

| Member | Description |
|---|---|
| `playMove()` | Khối di chuyển trái/phải (`A` / `D`). |
| `playRotate()` | Khối đổi hình khi xoay (`W`). |
| `playClearLine()` | Ăn được ít nhất một hàng. |
| `playGameOver()` | Khối mới không còn chỗ spawn. |
| `playStart()` | Hiện màn hình mở đầu. |

## 4. Class Diagram

```mermaid
classDiagram
    class Block {
        #char shape[4][4]
        +Block(initialShape)
        +virtual ~Block()
        +rotate(board, x, y) virtual
        +getShape() const
    }

    class OBlock {
        +rotate(board, x, y) override
    }

    class Board {
        -char cells[H][W]
        +Board()
        +isValidPlacement(shape, x, y) bool
        +placeBlock(block, x, y) void
        +removeLines() int
        +cellAt(row, col) char
        +reset() void
    }

    class Renderer {
        +draw(board, block, x, y, next, stats, paused) void
        +drawStartScreen(scores) void
        +drawGameOver(score, newHighScore) void
        +drawResults(scores, saved) void
        +askRestart() bool
    }

    class Game {
        -Board board
        -Renderer renderer
        -unique_ptr~Block~ currentBlock
        -unique_ptr~Block~ nextBlock
        -int x
        -int y
        -bool paused
        -bool gameOver
        -GameStats stats
        -HighScores highScores
        +run() void
        -spawnBlock() bool
        -handleInput(key) void
        -showStartScreen() bool
        -showResults() void
        -play() void
        -reset() void
    }

    class GameStats {
        -int score
        -int totalLines
        -int level
        +addClearedLines(lines) void
        +reset() void
        +getScore() int
        +getTotalLines() int
        +getLevel() int
        +getDropDelay() int
    }

    class HighScores {
        -string path
        -vector~ScoreEntry~ entries
        +load() void
        +save() bool
        +qualifies(score) bool
        +add(name, score) void
        +getEntries() const
    }

    class Audio {
        +playMove()$ void
        +playRotate()$ void
        +playClearLine()$ void
        +playGameOver()$ void
        +playStart()$ void
    }

    Block <|-- OBlock
    Game *-- Board : owns
    Game *-- Renderer : owns
    Game *-- GameStats : owns
    Game *-- HighScores : owns
    Game *-- Block : owns currentBlock
    Game ..> OBlock : creates
    Game ..> Renderer : uses
    Game ..> Audio : uses
    Board ..> Block : uses
    Block ..> Board : validates rotation
    Renderer ..> Board : reads state
    Renderer ..> Block : reads shape
    Renderer ..> GameStats : reads stats
    Renderer ..> HighScores : reads entries
```

### Relationships

- **Inheritance:** `OBlock` kế thừa `Block` và override phương thức `rotate()`.
- **Composition:** `Game` sở hữu một đối tượng `Board`.
- **Composition:** `Game` sở hữu một đối tượng `Renderer`.
- **Composition:** `Game` sở hữu một đối tượng `GameStats`.
- **Composition:** `Game` sở hữu một đối tượng `HighScores`.
- **Composition:** `Game` sở hữu khối hiện tại thông qua `std::unique_ptr<Block>`.
- **Dependency:** `Game` tạo đối tượng `OBlock` thông qua factory function `createBlock()`.
- **Dependency:** `Game` sử dụng `Renderer` để hiển thị khung hình và hỏi chơi lại.
- **Dependency:** `Game` gọi `Audio` để phát âm thanh theo sự kiện.
- **Dependency:** `Board` sử dụng `Block` khi đặt khối lên bàn chơi.
- **Dependency:** `Block` sử dụng `Board` để kiểm tra vị trí sau khi xoay.
- **Dependency:** `Renderer` đọc trạng thái `Board`, hình dạng `Block`, `GameStats` và `HighScores` để dựng khung hình.

## 5. OOP Principles

Thiết kế áp dụng các nguyên tắc OOP sau:

- **Encapsulation:** Dữ liệu và hành vi của từng thành phần được tổ chức trong các lớp tương ứng. `shape` là `protected`, `cells` là `private`; bên ngoài chỉ truy cập qua các phương thức công khai như `getShape()` và `cellAt()`.
- **Inheritance:** `OBlock` kế thừa các thuộc tính và hành vi chung từ `Block`, bao gồm cả constructor.
- **Polymorphism:** `rotate()` được khai báo virtual và override trong `OBlock`, cho phép mỗi loại khối có hành vi xoay riêng. `Game` luôn gọi `rotate()` qua con trỏ `Block`, không cần biết kiểu cụ thể của khối. Chỉ khối O cần override vì sáu loại còn lại dùng chung thuật toán xoay.
- **RAII:** `std::unique_ptr<Block>` tự động quản lý vòng đời của khối hiện tại, tránh phải giải phóng bộ nhớ thủ công.
