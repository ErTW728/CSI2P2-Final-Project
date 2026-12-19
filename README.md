# 關於如何在清大活下去 · 程設 Edition

這是 CSI2P2 的 2D 彈幕遊戲期末專案，使用 C++17 和 Allegro 5.2.7。以下以 Windows 64 位元、課程提供的 MinGW-w64（GCC 8.1.0）為例。

## 編譯與執行（Build & Run）

**快速開始**　如果 `MinGW`、`allegro` 和遊戲的 `SourceCode` 已放在同一層，請先關閉遊戲，直接雙擊 `SourceCode\build_and_run.bat`。它會重新編譯並在成功後自動啟動遊戲。

第一次從 GitHub 下載請從第 1 步開始。若只有 `game.exe`、DLL 和 `assets`，請看下方的「直接執行」。

### 1. 準備編譯環境和遊戲原始碼

1. 到[課程模板 v1.2.3 的下載頁](https://github.com/lightbulb12294/CSI2P2-Final-Project-Template/releases/tag/v1.2.3)，從 Assets 下載 [CSI2P-Final-Project-Template.zip](https://github.com/lightbulb12294/CSI2P2-Final-Project-Template/releases/download/v1.2.3/CSI2P-Final-Project-Template.zip)。解壓到可寫入的資料夾，保留完整的 `MinGW` 和 `allegro`。
2. 把模板原有的 `SourceCode` 重新命名為 `TemplateSourceCode`，保留範例並避免混入遊戲原始碼。
3. 下載[本遊戲的 main 分支 ZIP](https://github.com/ErTW728/CSI2P2-Final-Project/archive/refs/heads/main.zip)。解壓後，將直接包含 `Main.cpp` 和 `makefile` 的資料夾改名為 `SourceCode`，放到 `MinGW` 和 `allegro` 旁邊。

若使用 Git，第 3 步也可以在 `MinGW` 和 `allegro` 所在的資料夾執行以下指令。

```powershell
git clone https://github.com/ErTW728/CSI2P2-Final-Project.git SourceCode
```

編譯前確認資料夾結構如下。外層資料夾名稱可以不同，`makefile` 會從上一層的 `allegro` 尋找標頭與連結庫。

```text
CSI2P2-Final-Project/
├── MinGW/
│   └── bin/              make.exe、g++.exe、gcc.exe、windres.exe
├── allegro/
│   ├── include/
│   └── lib/
└── SourceCode/
    ├── build_and_run.bat 雙擊即可重新編譯並啟動遊戲
    ├── README.md
    ├── makefile
    ├── Main.cpp
    ├── Game.cpp
    ├── assets/
    ├── 其他原始碼與子目錄
    └── *.dll
```

### 2. 雙擊 BAT 重新編譯並啟動

開啟遊戲的 `SourceCode` 資料夾，雙擊 `build_and_run.bat`。腳本會優先使用課程模板的 `..\MinGW\bin\make.exe` 執行 `debug`，不需要另外安裝 `mingw32-make` 或手動設定 PATH。

看到 `[1/2] Compiling the game...` 時請等待。成功後會顯示 `[2/2] Starting the game...`，並自動開啟剛編譯的 `game.exe`。如果顯示 `Compilation failed`，請查看上方的錯誤訊息。每次修改程式後，先關閉舊遊戲，再雙擊同一個 BAT 即可重建。

若只想驗證編譯與初始化，可以在 `SourceCode` 開啟 PowerShell，執行 `.\build_and_run.bat --test`。

### 手動編譯（選用）

先關閉正在執行的遊戲。在檔案總管開啟遊戲的 **`SourceCode`** 資料夾，在網址列輸入 `powershell` 後按 Enter，再逐行執行以下指令。

```powershell
$mingw = (Resolve-Path ..\MinGW\bin).Path
$env:Path = "$mingw;$env:Path"
make.exe debug
```

前兩行讓這個 PowerShell 視窗優先使用課程提供的編譯器，不會修改系統設定。第三行會依照 `makefile` 的規則，用 `g++` 把 C++ 原始碼編譯成物件檔，再連結 Allegro，產生 `SourceCode\game.exe`。整個過程不需要 BAT。

平常修改程式後，在同一個 PowerShell 視窗再次執行 `make.exe debug` 即可。要產生 Release 版，請改用 `make.exe release`。兩者都會覆寫同一個 `game.exe`，請等編譯成功再執行。

### 手動驗證與啟動

在同一個 `SourceCode` 目錄執行以下指令。

```powershell
.\game.exe --test
.\game.exe
```

第一行會測試 Allegro 核心和部分附加元件的初始化。看到 `Test mode completed.` 表示這項檢查通過。第二行才會開啟遊戲，請確認開始畫面正常顯示並能播放背景音樂。

## 直接執行

若拿到的是純執行版 ZIP，請先完整解壓到可寫入的資料夾，保留 `game.exe`、DLL 和 `assets` 的相對位置，再雙擊 `game.exe`。這個版本無須安裝 MinGW，若要重新編譯，請依第 1 步取得原始碼和工具。

## 遊戲操作與展示

- 在開始畫面按 Enter 或點擊開始。用 W、A、S、D 移動愛心，躲避攻擊並收集綠色彈幕。
- 點右上角齒輪，開啟 Help 查看完整規則及操作。
- 展示時可在開始畫面展開 Developer Mode，鎖定成績、理智或 Token，並使用 Skip Current Section 跳過目前階段。

## 常見問題

- **找不到 makefile 或出現 No rule to make target**　執行 `Get-Location` 和 `Test-Path .\makefile`。請在直接包含 `Main.cpp` 與 `makefile` 的資料夾編譯，避免解壓後多包一層目錄。
- **找不到 make、gcc、windres 或 cc1plus**　執行 `Get-Command make.exe, g++.exe, gcc.exe, windres.exe`，確認都指向同一套完整的課程 MinGW。避免混用其他架構的工具鏈。
- **找不到 Allegro 標頭或連結庫**　確認目前位置為 `SourceCode`，而 `..\allegro\include` 和 `..\allegro\lib` 都存在。
- **無法覆寫 game.exe**　先關閉舊遊戲視窗，確認解壓目錄可寫入後再編譯。
- **缺少 DLL、素材或聲音**　請完整解壓，從 `game.exe` 所在目錄啟動，並保留同層 DLL 和 `assets`。請確認 Windows 有可用的音訊輸出裝置。
- **中文或表情符號缺字**　遊戲會讀取 Windows 系統字型 Microsoft JhengHei 和 Segoe UI Emoji，請確認已安裝繁體中文字型。

本專案以 Hwann-Tzong Chen 老師課程的 CSI2P2 模板為基礎。可參閱 [Allegro 5 文件](https://liballeg.org/a5docs/trunk/)。
