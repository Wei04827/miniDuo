// 尺寸：iPad mini 2 是 1024×768；編譯時加 -DSM_PHONE 就是 iPhone 7 橫放的版本（同一份程式，由 miniDuo.m 最先引入）
// 手機版畫在 1227×690 的畫布上，整個視窗再縮成 667×375，所以小工具和圖示的畫法都不用改
// 比例照 Duo 打開的內螢幕：左右兩半各 4 欄、中間留折線的空隙；螢幕四角不做圓弧；一直列放得下三個小工具，7 比較扁，列距收緊一點
#ifdef SM_PHONE
#define SM_DEV @"iPhone"
#define SM_SOFT YES   // 越獄 App 在 iOS 15 拿不到 GPU，模糊改用 CPU 算，不然一開就閃退
enum { kRows = 6 };
static const CGFloat kW = 1227, kH = 690, kZoom = 667.0 / 1227.0, kRowH = 104;
static const CGFloat kHalf = 505, kPadX = 112, kPadY = 42, kGridW = 1007, kMid = 558;   // 半頁的寬、格子左上角、格子區的寬和中線
static const CGFloat kRailX = 1173, kRailTimeY = 52, kRailRingY = 94, kDockW = 78, kDockY = 376, kFindY = 632;
static const CGFloat kTopY = 4, kDotsY = 662, kPullX = 830;
static const NSUInteger kDockMax = 4;
#else
#define SM_DEV @"iPad"
#define SM_SOFT NO
enum { kRows = 6 };
static const CGFloat kW = 1024, kH = 768, kRowH = 112;
static const CGFloat kHalf = 443, kPadX = 53, kPadY = 60, kGridW = 886, kMid = 463;
static const CGFloat kRailX = 966, kRailTimeY = 52, kRailRingY = 95, kDockW = 78, kDockY = 424, kFindY = 711;   // 右緣中心線
static const CGFloat kTopY = 13, kDotsY = 730, kPullX = 640;
static const NSUInteger kDockMax = 5;
#endif
static const CGFloat kPageX = 966, kPageTimeY = 52, kPageRingY = 95;   // 內頁一律照 1024×768 排
