# 關於如何在清大活下去 · 程設 Edition

CSI2P2 期末專案，使用 C++17 與 Allegro 5.2.7 製作的 2D 彈幕遊戲。控制愛心躲避攻擊，管理成績與理智，撐過期末。

## 在 Windows 64 位元上編譯與執行

1. [下載完整專案 ZIP](https://github.com/ErTW728/CSI2P2-Final-Project/archive/refs/heads/main.zip)，解壓到可寫入的短路徑，例如 `C:\FinalDemo`。
2. 開啟同時包含 `MinGW`、`allegro` 和 `SourceCode` 的資料夾。三個資料夾請保持在同一層。
3. 進入 `SourceCode`，雙擊 **`build_and_run.bat`**。腳本會使用內附的 MinGW 重新編譯，成功後自動啟動 `game.exe`。再次編譯前請先關閉遊戲。

已附課程模板的編譯器與 Allegro，無須另外安裝開發工具或修改系統 PATH。

### 用 PowerShell 手動編譯

在三個資料夾所在的專案根目錄開啟 PowerShell，依序執行以下指令。

```powershell
Set-Location .\SourceCode
$mingw = (Resolve-Path ..\MinGW\bin).Path
$env:Path = "$mingw;$env:Path"
make.exe debug
.\game.exe --test
.\game.exe
```

`--test` 會檢查 Allegro 初始化，成功時顯示 `Test mode completed.`。最後一行會開啟遊戲。要編譯 Release 版，請將 `make.exe debug` 改為 `make.exe release`。

參閱[完整編譯說明和常見問題](SourceCode/README.md)、[音樂致謝](SourceCode/assets/sound/MUSIC_CREDITS.md)及[內附工具授權文件](MinGW/licenses/)。
