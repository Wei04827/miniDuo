# miniDuo

**繁體中文** | [English](README.en.md)

Turn a jailbroken iPad mini 2 (iOS 12) or a landscape iPhone 7 (iOS 15) into a desk console: a launcher with widgets, a control center, a second display for your Mac, and hooks for your own home server. It is a standalone app, not a SpringBoard tweak. Plain Objective‑C, no Xcode project, no dependencies. The interface follows the iPad’s language: Traditional Chinese on Chinese systems, English on everything else.

把越獄的 iPad mini 2（iOS 12），或橫放的 iPhone 7（iOS 15）變成桌上主控台：小工具主畫面、控制中心、Mac 副螢幕，還能接自己家裡的伺服器。純 Objective‑C，不用 Xcode 專案，沒有外部套件。

![主畫面](docs/images/home.jpg)

| | |
|---|---|
| ![-1 頁](docs/images/left.jpg) | ![小工具圖庫](docs/images/gallery.jpg) |
| ![天氣](docs/images/weather.jpg) | ![行事曆](docs/images/calendar.jpg) |
| ![靈感庫](docs/images/wall.jpg) | ![自己的網頁](docs/images/panel.jpg) |

### iPhone 7 橫放版

![iPhone 7 主畫面](docs/images/iphone-home.jpg)

| | |
|---|---|
| ![iPhone 7 -1 頁](docs/images/iphone-left.jpg) | ![iPhone 7 小工具頁](docs/images/iphone-page2.jpg) |

截圖裡的行程、歌曲、設備都是假資料。

## 先看這裡

- **這是獨立的 App，不是 SpringBoard 外掛。** 它不會改 iPad 原本的主畫面，也不會注入系統。改 SpringBoard 的做法一出錯，整台的主畫面會跟著當掉；miniDuo 自己當掉，通常只會關掉它自己，回到原本的主畫面。
- **一定要越獄。** App 裝在 `/Applications`（iPhone 版是 `/var/jb/Applications`），用了系統私有介面和特殊權限，不能上架，也不能用一般簽名安裝。
- **只在兩台機器上跑過**，版面都寫死，其他尺寸會跑版：
  - iPad 版：iPad mini 2（iPad4,4）、iOS 12.5.8、Chimera 越獄（rootful），1024×768 點
  - iPhone 版：iPhone 7、iOS 15.8.4、Dopamine 越獄（rootless），橫放 667×375 點
- **建議裝 OpenSSH**，讓電腦直接操作 iPad：安裝和更新 App、看當機紀錄都不用碰 iPad，自己編譯的話安裝腳本也靠它。只用安裝檔、平常使用 miniDuo 都不需要。
- 越獄和改系統有風險，請先備份。

## 功能

- 主畫面：兩頁並排，圖示和小工具在同一個格子裡拖動、疊放，最多六頁；往右滑是 -1 頁，往左滑到底是 App 資料庫
- 小工具：天氣、降雨與空氣、行事曆、月曆、提醒事項、照片、時鐘、電池、日期倒數、設備狀態、用量、靈感庫、正在播放、今日、家。資料太久沒更新會標出是幾點的
- 控制中心：從右上角往下滑。飛航、Wi‑Fi、藍牙、勿擾、亮度、音量、掃 QR Code（依賴系統相機，部分越獄環境下 mini 2 相機可能無法使用）
- 設定頁：天氣地點、伺服器、主畫面上的網頁，直接在 iPad 上改
- 內建頁面：行事曆、提醒事項、照片、檔案、瀏覽器、天氣、待機畫面
- 待機畫面：點右上角的時間進去，左右滑三頁（日期月曆＋指針鐘、大月曆、正在播放＋指針鐘），點一下離開
- 副螢幕：接收 Mac 上 [OpenDisplay](https://github.com/peetzweg/opendisplay) 的畫面，USB 或 Wi‑Fi
- 接自己的伺服器：音量、檯燈、情境、正在播放、新聞、任何網頁

iPhone 版跟 iPad 版是同一份程式，差在這幾點：

- 每頁 4 列、Dock 4 個，預設不顯示圖示名稱（編輯時可以打開）
- 相機、天氣、行事曆這些直接開系統的 App；設定、靈感庫、日期倒數、副螢幕在 miniDuo 裡開，目前是 iPad 版面整頁縮小，字會比較小
- 螢幕照系統的時間關，要常亮從主畫面「家」小工具的眼睛按鈕開

沒有伺服器也能用，只是「正在播放」「今日」「家」這幾塊會顯示連不到。

## 安裝

### 用安裝檔（不用電腦）

1. 到 [Releases](https://github.com/Wei04827/miniDuo/releases) 下載對應的 `.deb`，用 Sileo 或 Filza 打開來裝
   - iPad mini 2、iOS 12、一般（rootful）越獄：`…_iphoneos-arm.deb`
   - iPhone 7、iOS 15、rootless 越獄（例如 Dopamine）：`…_iphoneos-arm64.deb`
2. 打開 miniDuo，點主畫面上的「miniDuo 設定」：天氣地點、伺服器位址、要放在主畫面的網頁都在這裡改

也可以從電腦裝：

```sh
scp dev.miniduo.app_1.3_iphoneos-arm.deb root@<iPad 的 IP>:/var/root/
ssh root@<iPad 的 IP> dpkg -i /var/root/dev.miniduo.app_1.3_iphoneos-arm.deb
```

更新時直接裝新的，設定和排好的主畫面會留著。移除也是，要清乾淨再刪 `/var/mobile/Library/miniDuo/`。

兩個檔案不能互換：尺寸、安裝位置、需要的系統版本都不一樣。

### 自己編譯

需要：Mac、Xcode 命令列工具、還能編 arm64 iOS 12 的 iPhoneOS SDK（開發時用 15.6）、iPad 上有 OpenSSH。

```sh
export SDK=~/path/to/iPhoneOS15.6.sdk
./build_and_install.sh                                       # 只編譯
./build_and_install.sh --deb                                 # 做成安裝檔 build/*.deb
IPAD_HOST=root@<iPad 的 IP> ./build_and_install.sh --install   # 直接裝到 iPad

./build_and_install.sh --iphone                              # iPhone 7 版，輸出在 build-iphone/
./build_and_install.sh --iphone --deb
IPHONE_HOST=root@<iPhone 的 IP> ./build_and_install.sh --iphone --install
```

SSH 要用特定金鑰就加 `SSH_KEY=~/.ssh/<金鑰>`。越獄後請馬上改掉 `root` 和 `mobile` 的預設密碼。

### 換成新版的原廠圖示（自己編譯才有）

主畫面上其他 App 的圖示，平常是執行時從裝置讀出來，再套上新的圓角和玻璃亮邊。手邊的 Mac 是 macOS 26 以上的話，可以把上面的新版圖示拿來用：

```sh
swift icons/export_mac_icons.swift     # 輸出到 icons/local/，再編譯安裝就會包進去
```

這些圖屬於 Apple，只給自己的裝置用：`icons/local/` 不進 git，`--deb` 也不會包。

### config.json

設定頁改的就是 iPad 上的 `/var/mobile/Library/miniDuo/config.json`，也可以自己改檔案再重開 App。自己編譯的話，可以先 `cp config.example.json config.json` 填好，會當成預設值包進去（`--deb` 不會包）。

| 欄位 | 內容 |
|---|---|
| `server` | 伺服器位址，例如 `http://192.0.2.10:8787`。留空就只用本機功能 |
| `city`、`lat`、`lon` | 抓不到定位時，天氣用的地點 |
| `locate` | 設 `false` 就不用定位，固定用上面的地點 |
| `pages` | 主畫面上要放的網頁：`title`、`path`、`glyph`（panel、remote、music、ball、chart、flag、cloud）、`color`；`stay` 設 `true` 就不會在閒置十分鐘後自動回主畫面 |

### 介面語言

跟著 iPad 的系統語言：中文系統顯示繁體中文，其他語言顯示英文。日期、天氣地名、權限說明會一起換；自己伺服器送來的內容照原樣顯示。

要加別的語言：把 `en.lproj` 複製一份改名（日文是 `ja.lproj`），翻譯裡面兩個檔案等號右邊的字，重新編譯。編譯時會檢查有沒有漏翻。版面是照中文和英文調的，字太長的要自己看一遍。

## 先用假資料試

```sh
python3 server/demo_server.py                  # 只用 Python 標準函式庫
python3 server/make_events.py > events.json    # 假的行程檔，傳到 iPad 的 /var/mobile/Library/miniDuo/events.json
```

- 要接自己的設備：照 [docs/API.md](docs/API.md) 的格式改 `demo_server.py`
- 想知道為什麼這樣做、踩過哪些坑：[docs/GUIDE.md](docs/GUIDE.md)

伺服器走 http，沒有加密，只適合放在自己家裡的網路，不要直接開到外網。

## 相關專案

[影音盒 TV Box](https://github.com/Wei04827/tv-box)：把接電視的舊 Mac 變成看片機，手機當遙控器。兩個專案各自獨立，不用一起裝。

## 授權

程式碼 MIT。`LegacyDisplay/` 是 [opendisplay-legacy-ios](https://github.com/shuft/opendisplay-legacy-ios) 的連線核心，MIT，授權在該資料夾。`icons/` 的圖都是自己畫的，原稿在 `icons/src/`。

天氣資料來自 [Open‑Meteo](https://open-meteo.com/)。miniDuo 跟 Apple、Spotify 和上面提到的其他專案沒有關係；截圖裡其他 App 的圖示屬於各自的公司，程式是在執行時從裝置讀出來的，沒有附在這裡。
