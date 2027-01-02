# miniDuo

[繁體中文](README.md) | **English**

Turn a jailbroken iPad mini 2 (iOS 12) or a landscape iPhone 7 (iOS 15) into a desk console: a launcher with widgets, a control center, a second display for your Mac, and hooks for your own home server. It is a standalone app, not a SpringBoard tweak. Plain Objective‑C, no Xcode project, no external dependencies. The interface follows the iPad’s language: Traditional Chinese on Chinese systems, English on everything else.

![Home screen](docs/images/en/home.jpg)

| | |
|---|---|
| ![-1 page](docs/images/en/left.jpg) | ![Widget gallery](docs/images/en/gallery.jpg) |
| ![Weather](docs/images/en/weather.jpg) | ![Calendar](docs/images/en/calendar.jpg) |
| ![Inspiration wall](docs/images/en/wall.jpg) | ![Custom web page](docs/images/en/panel.jpg) |

### iPhone 7, landscape

![iPhone 7 home screen](docs/images/en/iphone-home.jpg)

| | |
|---|---|
| ![iPhone 7 -1 page](docs/images/en/iphone-left.jpg) | ![iPhone 7 widget page](docs/images/en/iphone-page2.jpg) |

Events, songs, and devices shown in the screenshots are mock data.

## Read this first

- **Standalone app, not a SpringBoard tweak.** It does not modify the stock iPad home screen or inject into system processes. If a SpringBoard tweak crashes, the whole home screen goes down; if miniDuo crashes, it simply exits back to the stock home screen.
- **Jailbreak required.** The app installs to `/Applications` (`/var/jb/Applications` on the iPhone) and relies on private iOS APIs and special entitlements. It cannot be uploaded to the App Store or sideloaded with standard signing.
- **Tested on two devices only.** Both layouts are hardcoded, so other screen sizes will look misaligned:
  - iPad build: iPad mini 2 (`iPad4,4`), iOS 12.5.8, Chimera jailbreak (rootful), 1024×768 pt
  - iPhone build: iPhone 7, iOS 15.8.4, Dopamine jailbreak (rootless), landscape 667×375 pt
- **OpenSSH recommended** so you can manage the iPad from your computer (install/update builds, read crash logs, and run the build script). Not required if you only install the `.deb` release.
- Jailbreaking and modifying system files carry risks — back up your device first.

## Features

- **Home screen:** Dual-page landscape layout where app icons and widgets share the same grid (drag, rearrange, stack; up to 6 pages). Swipe right for the -1 page, swipe all the way left for the App Library.
- **Widgets:** Weather, Rain & Air Quality, Calendar, Month Calendar, Reminders, Photos, Clock, Battery, Date Countdown, Device Status, Usage, Inspiration Wall, Now Playing, Today, and Home. Stale data displays its last-updated timestamp.
- **Control Center:** Swipe down from the top-right corner for Airplane Mode, Wi‑Fi, Bluetooth, Do Not Disturb, brightness, volume, and QR scanner *(requires a working system camera; on some jailbroken iPad mini 2 setups the camera may be unavailable)*.
- **In-app Settings:** Edit weather location, home server URL, and pinned web pages directly on the iPad.
- **Built-in views:** Calendar, Reminders, Photos, Files, Browser, Weather, and Standby.
- **Standby:** Tap the time at the top right, then swipe between three pages: date and calendar with an analog clock, a large calendar, and Now Playing with an analog clock. Tap anywhere to leave.
- **Second display:** Receives Mac screen output from [OpenDisplay](https://github.com/peetzweg/opendisplay) over USB or Wi‑Fi.
- **Home server hooks:** Volume, desk lamp, scenes, now playing, news, or any custom web page.

The iPhone build uses the same source, with a few differences:

- Four rows per page, four Dock icons, and icon names hidden by default (turn them on while editing)
- Camera, Weather, Calendar and other stock apps open directly. Settings, Inspiration, Countdown and the second display open inside miniDuo; for now these are the iPad pages scaled down, so their text is small
- The screen sleeps on the system schedule. Tap the eye button in the Home widget to keep it on

Works without a home server — only the "Now Playing", "Today", and "Home" widgets will show as disconnected.

## Installation

### Install from `.deb` (no computer required)

1. Download the matching `.deb` from [Releases](https://github.com/Wei04827/miniDuo/releases) and install it with Sileo or Filza.
   - iPad mini 2, iOS 12, rootful jailbreak: `…_iphoneos-arm.deb`
   - iPhone 7, iOS 15, rootless jailbreak (such as Dopamine): `…_iphoneos-arm64.deb`
2. Launch miniDuo and open **miniDuo Settings** on the home screen to configure your weather location, server address, and custom web pages.

Or install over SSH from a computer:

```sh
scp dev.miniduo.app_1.3_iphoneos-arm.deb root@<iPad IP>:/var/root/
ssh root@<iPad IP> dpkg -i /var/root/dev.miniduo.app_1.3_iphoneos-arm.deb
```

Installing a newer `.deb` preserves your settings and home screen layout. Uninstalling also keeps user data; delete `/var/mobile/Library/miniDuo/` to remove everything cleanly.

The two files are not interchangeable: screen size, install path and required iOS version all differ.

### Build from source

Requirements: macOS, Xcode Command Line Tools, an iPhoneOS SDK that still supports `arm64` / iOS 12 (built with SDK 15.6), and OpenSSH on the iPad.

```sh
export SDK=~/path/to/iPhoneOS15.6.sdk
./build_and_install.sh                                       # Compile only
./build_and_install.sh --deb                                 # Package build/*.deb
IPAD_HOST=root@<iPad IP> ./build_and_install.sh --install   # Build and install to iPad

./build_and_install.sh --iphone                              # iPhone 7 build, output in build-iphone/
./build_and_install.sh --iphone --deb
IPHONE_HOST=root@<iPhone IP> ./build_and_install.sh --iphone --install
```

Set `SSH_KEY=~/.ssh/<key>` if you use a specific SSH key. Remember to change the default `root` and `mobile` passwords right after jailbreaking.

### Use the newer stock icons (source builds only)

Icons of other apps are read from the device at runtime, then given the new corner shape and a glass rim. If your Mac runs macOS 26 or later, you can use its newer icons instead:

```sh
swift icons/export_mac_icons.swift     # Writes to icons/local/; the next build includes them
```

These images belong to Apple and are for your own devices only: `icons/local/` is ignored by git and never packed by `--deb`.

### `config.json`

The in-app Settings page edits `/var/mobile/Library/miniDuo/config.json` on the iPad (you can also edit it manually and relaunch). When building from source, run `cp config.example.json config.json` to bundle defaults (`--deb` excludes it).

| Field | Description |
|---|---|
| `server` | Home server URL, e.g. `http://192.0.2.10:8787`. Leave empty for standalone mode |
| `city`, `lat`, `lon` | Fallback weather location when GPS/location is unavailable |
| `locate` | Set to `false` to disable location lookup and always use the fixed coordinates above |
| `pages` | Custom web pages pinned to the home screen: `title`, `path`, `glyph` (`panel`, `remote`, `music`, `ball`, `chart`, `flag`, `cloud`), `color`; set `stay: true` to prevent returning to the home screen after 10 minutes of inactivity |

### Languages

The app follows the iPad’s system language: Traditional Chinese on Chinese systems, English on everything else. Dates, city names and permission prompts change with it. Content sent by your own server is shown as is.

To add a language, copy `en.lproj` (for example to `ja.lproj`), translate the right side of both files, and build again. The build stops if a line is missing. The layout was tuned for Chinese and English, so check long strings on the device.

## Try it with mock data

```sh
python3 server/demo_server.py --lang en        # Uses Python standard library only
python3 server/make_events.py en > events.json # Copy to /var/mobile/Library/miniDuo/events.json on the iPad
```

- Connect your own devices: adapt `demo_server.py` following [docs/API.md](docs/API.md)
- Design decisions & lessons learned: [docs/GUIDE.md](docs/GUIDE.md)

The demo server uses plain HTTP without encryption — keep it on your local home network and do not expose it directly to the internet.

## Related project

[TV Box (`Wei04827/tv-box`)](https://github.com/Wei04827/tv-box): Turn an old Mac plugged into a TV into an Apple TV-style streaming box with a phone remote. Independent project; not required for miniDuo.

## License

MIT License. `LegacyDisplay/` contains the connection core from [opendisplay-legacy-ios](https://github.com/shuft/opendisplay-legacy-ios) (MIT, license included in that folder). Icons in `icons/` are custom-drawn (sources in `icons/src/`).

Weather data powered by [Open‑Meteo](https://open-meteo.com/). miniDuo is not affiliated with Apple, Spotify, or any of the projects linked above. Third-party app icons shown in screenshots belong to their respective owners and are read directly from the device at runtime, not bundled in this repository.
