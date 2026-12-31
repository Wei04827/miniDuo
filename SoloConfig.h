// 設定檔。先讀 iPad 上的 /var/mobile/Library/miniDuo/config.json，沒有才用 App 裡附的那份（專案根目錄的 config.json）。
// 可以在「miniDuo 設定」裡改，也可以自己改檔案再重開 App，不用重新編譯。欄位說明在 README。
static NSString *const kDataDir = @"/var/mobile/Library/miniDuo";
static NSDictionary *gConfig;
static NSDictionary *SMConfig(void) {
    if (gConfig) return gConfig;
    for (NSString *p in @[[kDataDir stringByAppendingPathComponent:@"config.json"], [[NSBundle mainBundle] pathForResource:@"config" ofType:@"json"] ?: @""]) {
        NSData *d = [NSData dataWithContentsOfFile:p]; id j = d ? [NSJSONSerialization JSONObjectWithData:d options:0 error:nil] : nil;
        if ([j isKindOfClass:[NSDictionary class]]) return gConfig = j;
    }
    return gConfig = @{};
}
static BOOL SMConfigSave(NSDictionary *change) {   // 設定頁用：只改給的欄位（值給 NSNull 就拿掉），其他照舊。伺服器和網頁要重開 App 才換
    NSMutableDictionary *m = [SMConfig() mutableCopy];
    for (NSString *k in change) if (change[k] == [NSNull null]) [m removeObjectForKey:k]; else m[k] = change[k];
    NSData *d = [NSJSONSerialization dataWithJSONObject:m options:NSJSONWritingPrettyPrinted error:nil];
    [[NSFileManager defaultManager] createDirectoryAtPath:kDataDir withIntermediateDirectories:YES attributes:nil error:nil];
    if (!d || ![d writeToFile:[kDataDir stringByAppendingPathComponent:@"config.json"] atomically:YES]) return NO;
    gConfig = [m copy]; return YES;
}
static BOOL SMConfigLocate(void) { return ![SMConfig()[@"locate"] isEqual:@NO]; }   // NO：不用定位，天氣固定用 city、lat、lon
static NSString *SMServer(void) {   // 例：http://192.0.2.10:8787，結尾不要斜線；沒設定就是空字串，App 只用本機功能
    static NSString *s; static dispatch_once_t o;
    dispatch_once(&o, ^{ id v = SMConfig()[@"server"]; s = [v isKindOfClass:[NSString class]] ? v : @""; while ([s hasSuffix:@"/"]) s = [s substringToIndex:s.length - 1]; });
    return s;
}
static NSString *SMOffline(void) { return SMServer().length ? L(@"連不到伺服器") : L(@"還沒設定伺服器"); }
static NSArray<NSDictionary *> *SMConfigPages(void) {   // 主畫面上要放哪些自己伺服器的網頁
    id a = SMConfig()[@"pages"]; NSMutableArray *m = [NSMutableArray array];
    if ([a isKindOfClass:[NSArray class]] && SMServer().length) for (NSDictionary *d in a) if ([d isKindOfClass:[NSDictionary class]] && [d[@"title"] isKindOfClass:[NSString class]] && [d[@"path"] isKindOfClass:[NSString class]]) [m addObject:d];
    return m;
}
static UIColor *SMHexColor(id v, UIColor *other) {   // "#0A84FF"
    if (![v isKindOfClass:[NSString class]] || [v length] != 7) return other;
    unsigned x = 0; if (![[NSScanner scannerWithString:[v substringFromIndex:1]] scanHexInt:&x]) return other;
    return [UIColor colorWithRed:((x >> 16) & 255) / 255.0 green:((x >> 8) & 255) / 255.0 blue:(x & 255) / 255.0 alpha:1];
}
static double SMConfigNum(NSString *k, double other) { id v = SMConfig()[k]; return [v isKindOfClass:[NSNumber class]] ? [v doubleValue] : other; }
static NSString *SMConfigText(NSString *k, NSString *other) { id v = SMConfig()[k]; return [v isKindOfClass:[NSString class]] && [v length] ? v : other; }
