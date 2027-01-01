// 尺寸：iPad mini 2 是 1024×768；編譯時加 -DSM_PHONE 就是 iPhone 7 橫放的版本（同一份程式，由 miniDuo.m 最先引入）
// 手機版畫在 926×521 的畫布上，整個視窗再縮成 667×375，所以小工具和圖示的畫法都不用改
#ifdef SM_PHONE
#define SM_DEV @"iPhone"
#define SM_SOFT YES   // 越獄 App 在 iOS 15 拿不到 GPU，模糊改用 CPU 算，不然一開就閃退
enum { kRows = 4 };
static const CGFloat kW = 926, kH = 521, kZoom = 667.0 / 926.0;
static const CGFloat kHalf = 410, kPadX = 26, kPadY = 47, kGridW = 826, kMid = 420;   // 半頁的寬、格子左上角、格子區的寬和中線
static const CGFloat kRailX = 872, kRailTimeY = 32, kRailRingY = 72, kDockW = 72, kDockY = 261, kFindY = 451;
static const CGFloat kTopY = 7, kDotsY = 488, kPullX = 580;
static const NSUInteger kDockMax = 4;
#else
#define SM_DEV @"iPad"
#define SM_SOFT NO
enum { kRows = 6 };
static const CGFloat kW = 1024, kH = 768;
static const CGFloat kHalf = 443, kPadX = 53, kPadY = 60, kGridW = 886, kMid = 463;
static const CGFloat kRailX = 966, kRailTimeY = 52, kRailRingY = 95, kDockW = 78, kDockY = 424, kFindY = 711;   // 右緣中心線
static const CGFloat kTopY = 13, kDotsY = 730, kPullX = 640;
static const NSUInteger kDockMax = 5;
#endif
static const CGFloat kPageX = 966, kPageTimeY = 52, kPageRingY = 95;   // 內頁一律照 1024×768 排
