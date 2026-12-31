// miniDuo 設定：天氣地點、伺服器、主畫面上的網頁。存到 iPad 的 config.json（由 miniDuo.m 引入，排在 SoloPages.h 後面）
#import <spawn.h>
#import <signal.h>
extern char **environ;
static NSString *const kSettings = @"miniduo.settings";

// 伺服器和網頁要重開才換：先叫起另一個自己，這邊關掉，它再把 App 打開
static int SMOpenSelf(void) {
    pid_t p = getppid(); for (int i = 0; i < 50 && p > 1 && getppid() == p; i++) { usleep(100000); }
    usleep(500000);
    for (int i = 0; i < 3; i++) { if (SMOpenBundleID([NSBundle mainBundle].bundleIdentifier)) return 0; sleep(1); }
    return 1;
}
static BOOL SMRestart(void) {
    const char *me = [NSBundle mainBundle].executablePath.fileSystemRepresentation; char *const a[] = { (char *)me, "--open", NULL }; pid_t p = 0;
    posix_spawnattr_t t; posix_spawnattr_init(&t); posix_spawnattr_setflags(&t, POSIX_SPAWN_SETPGROUP); posix_spawnattr_setpgroup(&t, 0);
    int e = posix_spawn(&p, me, NULL, &t, a, environ); posix_spawnattr_destroy(&t); if (e) return NO;
    [[NSUserDefaults standardUserDefaults] synchronize]; exit(0);
}

@interface SMSettingsVC : SMPageVC <UITableViewDataSource, UITableViewDelegate, UITextFieldDelegate>
@property (nonatomic, copy) void (^placeChanged)(void);
@end
@implementation SMSettingsVC {
    UITableView *_table; UIView *_right; UILabel *_later, *_say; NSMutableArray<NSDictionary *> *_pages;
    NSInteger _row;   // 0 天氣、1 伺服器、2 起是網頁，最後一列是新增
    UITextField *_a, *_b; UISwitch *_sw; SMRoundBtn *_go; NSArray<SMRoundBtn *> *_glyphs, *_colors; NSString *_glyph, *_color;
    CLGeocoder *_geo; NSURLSessionTask *_task; NSInteger _turn; BOOL _dirty;
}
static NSArray<NSArray *> *SMPageGlyphs(void) { return @[@[@"panel", @(SMGlyphPanel), L(@"面板")], @[@"remote", @(SMGlyphRemote), L(@"遙控器")], @[@"music", @(SMGlyphQueue), L(@"音樂")], @[@"ball", @(SMGlyphBall), L(@"球")], @[@"chart", @(SMGlyphChart), L(@"圖表")], @[@"flag", @(SMGlyphFlag), L(@"旗子")], @[@"cloud", @(SMGlyphCloud), L(@"雲")]]; }
static NSArray<NSArray *> *SMPageColors(void) { return @[@[@"#0A84FF", L(@"藍")], @[@"#30A46C", L(@"綠")], @[@"#E8590C", L(@"橘")], @[@"#E5484D", L(@"紅")], @[@"#8E4EC6", L(@"紫")], @[@"#8E8E96", L(@"灰")], @[@"#34343A", L(@"黑")]]; }
static NSString *SMTrim(NSString *s) { return [s ?: @"" stringByTrimmingCharactersInSet:[NSCharacterSet whitespaceAndNewlineCharacterSet]]; }
// 「192.0.2.10:8787/」補成「http://192.0.2.10:8787」；看不懂回 nil，空的回空字串
static NSString *SMCleanServer(NSString *t) {
    t = SMTrim(t); if (!t.length) return @"";
    if ([t rangeOfString:@"://"].location == NSNotFound) t = [@"http://" stringByAppendingString:t];
    while ([t hasSuffix:@"/"]) t = [t substringToIndex:t.length - 1];
    NSURLComponents *c = [NSURLComponents componentsWithString:t]; NSString *s = c.scheme.lowercaseString;
    return c.host.length && !c.query && !c.fragment && ([s isEqual:@"http"] || [s isEqual:@"https"]) ? t : nil;
}

- (void)viewDidLoad {
    self.head = L(@"miniDuo 設定"); [super viewDidLoad];
    UIView *l = [self box:CGRectMake(53, 108, 400, 605)]; _right = [self box:CGRectMake(469, 108, 405, 605)]; [self load];
    _table = SMTable(CGRectMake(0, 0, 400, 520), self); [l addSubview:_table];
    _later = SMLabel(14, UIFontWeightMedium, 0.7); _later.numberOfLines = 2; _later.frame = CGRectMake(20, 536, 360, 48); [l addSubview:_later];
    _later.text = [NSString stringWithFormat:@"miniDuo %@", [NSBundle mainBundle].infoDictionary[@"CFBundleShortVersionString"]];
    [self pick:0];
}
- (void)load {
    _pages = [NSMutableArray array]; id a = SMConfig()[@"pages"];
    if ([a isKindOfClass:[NSArray class]]) for (NSDictionary *d in a) if ([d isKindOfClass:[NSDictionary class]] && [d[@"title"] isKindOfClass:[NSString class]] && [d[@"path"] isKindOfClass:[NSString class]]) [_pages addObject:d];
}
- (NSString *)server { return SMConfigText(@"server", @""); }
- (void)viewDidDisappear:(BOOL)a { [super viewDidDisappear:a]; [_geo cancelGeocode]; [_task cancel]; if (_dirty && !self.presentingViewController) SMRestart(); }   // 開不起來就照舊，下次打開 App 才換

// ---- 右邊的表單 ----
- (UITextField *)field:(NSString *)hint y:(CGFloat)y {
    UIView *b = [[UIView alloc] initWithFrame:CGRectMake(20, y, 365, 54)]; b.backgroundColor = WHITE(0.14); b.layer.cornerRadius = 14; [_right addSubview:b];
    UITextField *f = [[UITextField alloc] initWithFrame:CGRectMake(16, 0, 333, 54)]; f.textColor = [UIColor whiteColor]; f.font = [UIFont systemFontOfSize:19 weight:UIFontWeightMedium]; f.returnKeyType = UIReturnKeyDone; f.keyboardAppearance = UIKeyboardAppearanceDark; f.delegate = self; f.clearButtonMode = UITextFieldViewModeWhileEditing;
    f.autocorrectionType = UITextAutocorrectionTypeNo; f.autocapitalizationType = UITextAutocapitalizationTypeNone;
    f.attributedPlaceholder = [[NSAttributedString alloc] initWithString:hint attributes:@{ NSForegroundColorAttributeName: WHITE(0.5) }]; [b addSubview:f]; return f;
}
- (UISwitch *)toggle:(NSString *)t y:(CGFloat)y on:(BOOL)on {
    UILabel *l = SMLabel(18, UIFontWeightMedium, 1); l.text = t; l.frame = CGRectMake(24, y, 280, 44); [_right addSubview:l];
    UISwitch *s = [[UISwitch alloc] init]; s.on = on; s.accessibilityLabel = t; s.center = CGPointMake(385 - s.bounds.size.width / 2, y + 22); [_right addSubview:s]; return s;
}
- (SMRoundBtn *)button:(NSString *)t y:(CGFloat)y color:(UIColor *)c action:(SEL)a {
    SMRoundBtn *b = [SMRoundBtn glyph:SMGlyphNone scale:0 name:t target:self action:a]; b.word = t; b.idle = c; b.backgroundColor = c; b.frame = CGRectMake(20, y, 365, 52); [_right addSubview:b]; return b;
}
- (void)sayAt:(CGFloat)y { _say = SMLabel(15, UIFontWeightMedium, 0.8); _say.numberOfLines = 0; _say.frame = CGRectMake(24, y, 357, 84); [_right addSubview:_say]; }
- (void)say:(NSString *)t { _say.text = t; CGRect f = _say.frame; f.size.height = ceil([_say sizeThatFits:CGSizeMake(f.size.width, 200)].height); _say.frame = f; UIAccessibilityPostNotification(UIAccessibilityAnnouncementNotification, t); }
- (void)pick:(NSInteger)row {
    [self.view endEditing:YES]; _turn++; [_geo cancelGeocode]; [_task cancel]; _row = row; _a = _b = nil; _sw = nil; _glyphs = _colors = nil;
    for (UIView *v in [_right.subviews copy]) [v removeFromSuperview];
    UILabel *h = SMLabel(20, UIFontWeightBold, 1); h.frame = CGRectMake(24, 20, 357, 28); [_right addSubview:h];
    if (row == 0) {
        h.text = L(@"天氣地點"); _sw = [self toggle:L(@"自動定位") y:62 on:SMConfigLocate()]; [_sw addTarget:self action:@selector(locate) forControlEvents:UIControlEventValueChanged];
        _a = [self field:L(@"城市，例如：台北") y:120]; _a.text = SMConfigText(@"city", L(@"台北")); _go = [self button:L(@"固定用這個城市") y:188 color:RGB(0, 122, 255) action:@selector(city)]; [self sayAt:252]; [self placeNote];
    } else if (row == 1) {
        h.text = L(@"家裡的伺服器"); _a = [self field:@"192.0.2.10:8787" y:62]; _a.keyboardType = UIKeyboardTypeURL; _a.text = [self server];
        [self button:L(@"測試連線") y:130 color:WHITE(0.2) action:@selector(test)]; [self button:L(@"儲存") y:194 color:RGB(0, 122, 255) action:@selector(saveServer)]; [self sayAt:258];
        [self say:L(@"沒有伺服器就留空，天氣、行事曆、照片、副螢幕都照常能用。")];
    } else {
        NSDictionary *d = row - 2 < (NSInteger)_pages.count ? _pages[row - 2] : nil; h.text = d ? L(@"修改網頁") : L(@"新增網頁");
        _a = [self field:L(@"名稱，例如：燈光") y:62]; _a.text = d[@"title"]; _b = [self field:L(@"路徑，例如：lights.html") y:124]; _b.keyboardType = UIKeyboardTypeURL; _b.text = d[@"path"];
        NSMutableArray *g = [NSMutableArray array], *c = [NSMutableArray array]; CGFloat x = 20;
        for (NSArray *k in SMPageGlyphs()) { SMRoundBtn *b = [SMRoundBtn glyph:[k[1] integerValue] scale:0.5 name:k[2] target:self action:@selector(glyphTap:)]; b.frame = CGRectMake(x, 194, 44, 44); x += 53.5; [_right addSubview:b]; [g addObject:b]; }
        x = 20; for (NSArray *k in SMPageColors()) { SMRoundBtn *b = [SMRoundBtn glyph:SMGlyphNone scale:0 name:k[1] target:self action:@selector(colorTap:)]; b.idle = b.backgroundColor = SMHexColor(k[0], nil); b.frame = CGRectMake(x, 250, 44, 44); b.layer.borderColor = [UIColor whiteColor].CGColor; x += 53.5; [_right addSubview:b]; [c addObject:b]; }
        _glyphs = g; _colors = c; _glyph = [d[@"glyph"] isKindOfClass:[NSString class]] ? d[@"glyph"] : @"panel"; _color = [d[@"color"] isKindOfClass:[NSString class]] ? d[@"color"] : @"#0A84FF"; [self mark];
        _sw = [self toggle:L(@"開著時不自動回主畫面") y:308 on:[d[@"stay"] isEqual:@YES]];
        [self button:d ? L(@"儲存") : L(@"加入主畫面") y:368 color:RGB(0, 122, 255) action:@selector(savePage)]; if (d) [self button:L(@"刪除這個網頁") y:432 color:RGBA(255, 69, 58, 0.62) action:@selector(cutPage)];
        [self sayAt:d ? 496 : 432]; [self say:[self server].length ? L(@"路徑接在伺服器位址後面。") : L(@"要先設定伺服器，網頁才會出現在主畫面。")];
    }
    [_table reloadData]; [_table selectRowAtIndexPath:[NSIndexPath indexPathForRow:row inSection:0] animated:NO scrollPosition:UITableViewScrollPositionNone];
}
- (void)mark {
    [_glyphs enumerateObjectsUsingBlock:^(SMRoundBtn *b, NSUInteger i, BOOL *s) { b.on = [SMPageGlyphs()[i][0] isEqual:self->_glyph]; }];
    [_colors enumerateObjectsUsingBlock:^(SMRoundBtn *b, NSUInteger i, BOOL *s) { b.layer.borderWidth = [SMPageColors()[i][0] caseInsensitiveCompare:self->_color] == NSOrderedSame ? 3 : 0; }];
}
- (void)glyphTap:(SMRoundBtn *)b { _glyph = SMPageGlyphs()[[_glyphs indexOfObject:b]][0]; [self mark]; }
- (void)colorTap:(SMRoundBtn *)b { _color = SMPageColors()[[_colors indexOfObject:b]][0]; [self mark]; }
- (BOOL)keep:(NSDictionary *)d restart:(BOOL)r {
    if (!SMConfigSave(d)) { [self say:L(@"存不進去，檢查 iPad 的空間")]; return NO; }
    if (r) { _dirty = YES; _later.text = L(@"返回主畫面時會重新開啟一次，套用新設定"); } return YES;
}

// ---- 天氣 ----
- (void)placeNote { [self say:SMConfigLocate() ? [NSString stringWithFormat:L(@"現在顯示：%@。沒開定位或抓不到位置時，用上面填的城市。"), gCity] : [NSString stringWithFormat:L(@"固定顯示：%@"), gCity]]; }
- (void)locate {
    if (![self keep:@{ @"locate": @(_sw.on) } restart:NO]) { _sw.on = !_sw.on; return; }
    if (_placeChanged) _placeChanged(); [_table reloadData]; [_table selectRowAtIndexPath:[NSIndexPath indexPathForRow:0 inSection:0] animated:NO scrollPosition:UITableViewScrollPositionNone]; [self placeNote];
}
- (void)city {
    NSString *t = SMTrim(_a.text); if (!t.length) { [_a becomeFirstResponder]; return; }
    [_a resignFirstResponder]; [self say:L(@"查詢中…")]; if (!_geo) _geo = [CLGeocoder new]; [_geo cancelGeocode]; NSInteger me = ++_turn;
    [_geo geocodeAddressString:t inRegion:nil preferredLocale:SMLocale() completionHandler:^(NSArray<CLPlacemark *> *p, NSError *e) {
        if (me != self->_turn) return; CLPlacemark *k = p.firstObject;
        if (!k.location) { [self say:e.code == kCLErrorNetwork ? L(@"連不上網路，城市沒有改") : L(@"找不到這個地方，換個寫法試試，例如加上國家")]; return; }
        CLLocationCoordinate2D c = k.location.coordinate;
        if (![self keep:@{ @"city": t, @"lat": @(round(c.latitude * 100) / 100), @"lon": @(round(c.longitude * 100) / 100), @"locate": @NO } restart:NO]) return;
        if (self->_placeChanged) self->_placeChanged(); [self pick:0];
        NSMutableArray *w = [NSMutableArray array]; for (NSString *s in @[k.country ?: @"", k.administrativeArea ?: @"", k.locality ?: @""]) if (s.length && ![w containsObject:s]) [w addObject:s];
        [self say:[NSString stringWithFormat:L(@"已改成 %@（%@）。不對的話，城市前面加上國家再查一次。"), t, [w componentsJoinedByString:@" "]]];
    }];
}

// ---- 伺服器 ----
- (void)test {
    NSString *s = SMCleanServer(_a.text); [_a resignFirstResponder]; if (!s.length) { [self say:s ? L(@"先填伺服器位址") : L(@"位址看不懂，格式像 192.0.2.10:8787")]; return; }
    [_task cancel]; NSInteger me = ++_turn; [self say:L(@"連線中…")];
    _task = [[NSURLSession sharedSession] dataTaskWithRequest:[NSURLRequest requestWithURL:[NSURL URLWithString:[s stringByAppendingString:@"/api/state"]] cachePolicy:NSURLRequestReloadIgnoringLocalCacheData timeoutInterval:6] completionHandler:^(NSData *d, NSURLResponse *r, NSError *e) {
        id j = d.length ? [NSJSONSerialization JSONObjectWithData:d options:0 error:nil] : nil; NSInteger code = e ? -1 : [(NSHTTPURLResponse *)r statusCode];
        dispatch_async(dispatch_get_main_queue(), ^{
            if (me != self->_turn) return;
            [self say:e ? L(@"連不到。確認伺服器有開、iPad 和它在同一個網路。") : code == 200 && [j isKindOfClass:[NSDictionary class]] ? L(@"連上了，可以儲存。") : [NSString stringWithFormat:L(@"有回應，但不是 miniDuo 的格式（%ld）。"), (long)code]];
        });
    }]; [_task resume];
}
- (void)saveServer {
    NSString *s = SMCleanServer(_a.text); [_a resignFirstResponder]; _turn++; if (!s) { [self say:L(@"位址看不懂，格式像 192.0.2.10:8787")]; return; }
    if ([s isEqual:[self server]]) { [self say:L(@"跟原本一樣，沒有改")]; return; }
    if (![self keep:@{ @"server": s } restart:YES]) return; [self pick:1]; [self say:s.length ? L(@"已儲存。") : L(@"已儲存，只用本機功能。")];
}

// ---- 網頁 ----
- (void)savePage {
    NSString *n = SMTrim(_a.text), *p = SMTrim(_b.text), *s = [self server]; if (!n.length) { [_a becomeFirstResponder]; return; }
    if (s.length && [p hasPrefix:s]) p = [p substringFromIndex:s.length];
    while ([p hasPrefix:@"/"]) p = [p substringFromIndex:1];
    if (!p.length) { [_b becomeFirstResponder]; return; }
    if ([p rangeOfString:@"://"].location != NSNotFound) { [self say:L(@"這裡只能放自己伺服器上的網頁，填位址後面那一段就好")]; return; }
    if (![NSURL URLWithString:[@"http://a/" stringByAppendingString:p]]) p = [p stringByAddingPercentEncodingWithAllowedCharacters:[NSCharacterSet URLQueryAllowedCharacterSet]];   // 中文、空白
    NSInteger i = _row - 2; for (NSInteger k = 0; k < (NSInteger)_pages.count; k++) if (k != i && [_pages[k][@"path"] isEqual:p]) { [self say:[NSString stringWithFormat:L(@"「%@」已經用了這個路徑"), _pages[k][@"title"]]]; return; }
    BOOL old = i < (NSInteger)_pages.count; NSMutableDictionary *d = old ? [_pages[i] mutableCopy] : [NSMutableDictionary dictionary];
    d[@"title"] = n; d[@"path"] = p; d[@"glyph"] = _glyph; d[@"color"] = _color; if (_sw.on) d[@"stay"] = @YES; else [d removeObjectForKey:@"stay"];
    NSMutableArray *m = [_pages mutableCopy]; if (old) m[i] = d; else [m addObject:d];
    if (![self keep:@{ @"pages": m } restart:YES]) return; [self load]; [self pick:2 + i]; [self say:L(@"已儲存。")];
}
- (void)cutPage {
    UIAlertController *q = [UIAlertController alertControllerWithTitle:[NSString stringWithFormat:L(@"刪除「%@」？"), _pages[_row - 2][@"title"]] message:L(@"只會從 iPad 主畫面拿掉，伺服器上的網頁不會動。") preferredStyle:UIAlertControllerStyleAlert];
    [q addAction:[UIAlertAction actionWithTitle:L(@"取消") style:UIAlertActionStyleCancel handler:nil]];
    [q addAction:[UIAlertAction actionWithTitle:L(@"刪除") style:UIAlertActionStyleDestructive handler:^(UIAlertAction *x) { [self cutNow]; }]]; [self presentViewController:q animated:YES completion:nil];
}
- (void)cutNow { NSMutableArray *m = [_pages mutableCopy]; [m removeObjectAtIndex:_row - 2]; if ([self keep:@{ @"pages": m } restart:YES]) { [self load]; [self pick:2 + _pages.count]; } }

#ifdef SM_SHOT
- (void)shotStep:(int)n {
    if (n == 1) { _a.text = @"高雄"; [self city]; }
    if (n == 2) { [self pick:1]; _a.text = [NSString stringWithContentsOfFile:@"/tmp/miniduo_settings" encoding:NSUTF8StringEncoding error:nil]; [self test]; }
    if (n == 3) [self saveServer];
    if (n == 4) { [self pick:2 + _pages.count]; _a.text = @"燈光"; _b.text = @"/lights.html"; _glyph = @"remote"; _color = @"#E8590C"; [self mark]; }
    if (n == 5) [self savePage];
}
#endif
- (BOOL)textFieldShouldReturn:(UITextField *)f { [f resignFirstResponder]; return NO; }
- (NSInteger)tableView:(UITableView *)t numberOfRowsInSection:(NSInteger)s { return 3 + _pages.count; }
- (CGFloat)tableView:(UITableView *)t heightForRowAtIndexPath:(NSIndexPath *)p { return 70; }
- (UITableViewCell *)tableView:(UITableView *)t cellForRowAtIndexPath:(NSIndexPath *)p {
    UITableViewCell *c = SMCell(t); NSInteger i = p.row; NSDictionary *d = i > 1 && i - 2 < (NSInteger)_pages.count ? _pages[i - 2] : nil;
    c.textLabel.text = i == 0 ? L(@"天氣地點") : i == 1 ? L(@"家裡的伺服器") : d ? d[@"title"] : L(@"＋ 新增網頁");
    c.detailTextLabel.text = i == 0 ? (SMConfigLocate() ? L(@"自動定位") : SMConfigText(@"city", L(@"台北"))) : i == 1 ? ([self server].length ? [self server] : L(@"沒有設定")) : d ? d[@"path"] : L(@"把自己伺服器的網頁放到主畫面"); return c;
}
- (void)tableView:(UITableView *)t didSelectRowAtIndexPath:(NSIndexPath *)p { if (p.row != _row) [self pick:p.row]; }
@end
