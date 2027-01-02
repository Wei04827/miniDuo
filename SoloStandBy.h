// 待機顯示：點右上角時間進來，左右滑三頁，點任何地方回去（照 iPhone Duo 立起來的樣子）
// 1 日期月曆＋指針鐘　2 大月曆疊日期　3 音樂月曆＋指針鐘（黃底）
// 尺寸照 667×375 排，Q() 換成現在的畫布；iPad 比較高，內容放中間。由主程式引入，排在 SMGlyphImage 後面
#define Q(x) ((x) * kW / 667.0)
#define QY(y) (Q(y) + (kH - Q(375)) / 2)
#if !__has_include("SoloLang.h")   // 沒有語言檔的版本只有中文
#define L(s) (s)
#define SM_NOLANG
static NSString *SMMonth(NSInteger m) { return [NSString stringWithFormat:@"%ld月", (long)m]; }
static NSLocale *SMLocale(void) { return [NSLocale localeWithLocaleIdentifier:@"zh_TW"]; }
#endif
static UIColor *DFC(CGFloat r, CGFloat g, CGFloat b) { return [UIColor colorWithRed:r / 255 green:g / 255 blue:b / 255 alpha:1]; }
typedef struct { __unsafe_unretained UIColor *bg, *ink, *soft, *hot; } DFInk;
static NSCalendar *DFCal(void) { static NSCalendar *c; static dispatch_once_t o; dispatch_once(&o, ^{ c = [NSCalendar calendarWithIdentifier:NSCalendarIdentifierGregorian]; c.firstWeekday = 1; }); return c; }
static NSDateComponents *DFParts(NSDate *d) { return [DFCal() components:NSCalendarUnitYear | NSCalendarUnitMonth | NSCalendarUnitDay | NSCalendarUnitWeekday | NSCalendarUnitHour | NSCalendarUnitMinute | NSCalendarUnitSecond fromDate:d]; }
static NSArray *DFWeek(void) { return @[L(@"日"), L(@"一"), L(@"二"), L(@"三"), L(@"四"), L(@"五"), L(@"六")]; }
static UILabel *DFLabel(UIView *v, CGFloat z, UIFontWeight w, CGRect f) { UILabel *l = [[UILabel alloc] initWithFrame:f]; l.font = [UIFont systemFontOfSize:z weight:w]; [v addSubview:l]; return l; }

// 圓角方形指針鐘。長度都是半徑的比例，從 01、04 兩張圖量的
@interface DFDial : UIView
@end
@implementation DFDial { CAShapeLayer *_h, *_m, *_s; NSInteger _sec; }
- (CAShapeLayer *)shape:(UIBezierPath *)p fill:(UIColor *)f stroke:(UIColor *)s width:(CGFloat)w { CAShapeLayer *l = [CAShapeLayer layer]; l.frame = self.bounds; l.path = p.CGPath; l.fillColor = f.CGColor; l.strokeColor = s.CGColor; l.lineWidth = w; l.lineCap = kCALineCapRound; [self.layer addSublayer:l]; return l; }
- (CAShapeLayer *)hand:(CGFloat)len ink:(UIColor *)c edge:(UIColor *)e {
    CGFloat R = self.bounds.size.width / 2, w = 0.068 * R;
    UIBezierPath *p = [UIBezierPath bezierPathWithRoundedRect:CGRectMake(R - w / 2, R - R * len, w, R * (len - 0.15)) cornerRadius:w / 2];
    [p appendPath:[UIBezierPath bezierPathWithRect:CGRectMake(R - 0.015 * R, R - 0.19 * R, 0.03 * R, 0.19 * R)]];
    CAShapeLayer *l = [self shape:p fill:e stroke:e width:0.03 * R], *i = [CAShapeLayer layer]; i.path = p.CGPath; i.fillColor = c.CGColor; [l addSublayer:i]; return l;   // 底色細邊，壓到數字和刻度時分得開
}
- (void)paint:(DFInk)k {
    for (UIView *v in [self.subviews copy]) [v removeFromSuperview];
    for (CALayer *l in [self.layer.sublayers copy]) [l removeFromSuperlayer];
    CGFloat R = self.bounds.size.width / 2; UIBezierPath *big = [UIBezierPath bezierPath], *small = [UIBezierPath bezierPath];
    for (int i = 0; i < 60; i++) {
        CGFloat a = i * M_PI / 30 - M_PI_2, x = cos(a), y = sin(a), o = (R - 2) / pow(pow(fabs(x), 6.5) + pow(fabs(y), 6.5), 1 / 6.5), n = o - R * (i % 15 == 0 ? 0.19 : i % 5 == 0 ? 0.31 : 0.11);
        UIBezierPath *p = i % 5 ? small : big; [p moveToPoint:CGPointMake(R + x * n, R + y * n)]; [p addLineToPoint:CGPointMake(R + x * o, R + y * o)];
    }
    [self shape:small fill:nil stroke:k.soft width:0.016 * R]; [self shape:big fill:nil stroke:k.ink width:0.018 * R];
    NSArray *t = @[@"12", @"3", @"6", @"9"];
    for (int i = 0; i < 4; i++) {
        CGFloat a = i * M_PI_2 - M_PI_2, q = R * (i % 2 ? 0.625 : 0.57); UILabel *l = DFLabel(self, 0.285 * R, UIFontWeightSemibold, CGRectMake(0, 0, Q(90), Q(60)));
        l.text = t[i]; l.textColor = k.ink; l.textAlignment = NSTextAlignmentCenter; l.center = CGPointMake(R + cos(a) * q, R + sin(a) * q);
    }
    UIBezierPath *(^dot)(CGFloat) = ^(CGFloat r) { return [UIBezierPath bezierPathWithOvalInRect:CGRectMake(R - r * R, R - r * R, 2 * r * R, 2 * r * R)]; };
    _h = [self hand:0.58 ink:k.ink edge:k.bg]; _m = [self hand:0.98 ink:k.ink edge:k.bg]; [self shape:dot(0.068) fill:k.ink stroke:nil width:0];
    _s = [self shape:[UIBezierPath bezierPathWithRect:CGRectMake(R - 0.0095 * R, 0.01 * R, 0.019 * R, 1.15 * R)] fill:k.hot stroke:nil width:0];
    [self shape:dot(0.046) fill:k.hot stroke:nil width:0]; [self shape:dot(0.021) fill:k.bg stroke:nil width:0]; _sec = -1;
}
- (void)tick:(NSDateComponents *)d {
    [CATransaction begin]; [CATransaction setDisableActions:YES];
    _h.transform = CATransform3DMakeRotation((d.hour % 12 + d.minute / 60.0) * M_PI / 6, 0, 0, 1); _m.transform = CATransform3DMakeRotation((d.minute + d.second / 60.0) * M_PI / 30, 0, 0, 1); _s.transform = CATransform3DMakeRotation(d.second * M_PI / 30, 0, 0, 1);
    [CATransaction commit];
    if (self.window && _sec != d.second) { CABasicAnimation *a = [CABasicAnimation animationWithKeyPath:@"transform.rotation.z"]; a.fromValue = @(d.second * M_PI / 30); a.toValue = @((d.second + 1.2) * M_PI / 30); a.duration = 1.2; a.fillMode = kCAFillModeForwards; a.removedOnCompletion = NO; [_s addAnimation:a forKey:@"sweep"]; }   // 秒針連續走；動畫比一秒長一點，下一秒接上前不會頓
    _sec = d.second;
}
@end

// 左下角小月曆
@interface DFMonth : UIView
@end
@implementation DFMonth
- (void)paint:(DFInk)k day:(NSDateComponents *)d count:(NSInteger)days {
    for (UIView *v in [self.subviews copy]) [v removeFromSuperview];
    UILabel *m = DFLabel(self, Q(13.5), UIFontWeightSemibold, CGRectMake(Q(7), 0, Q(120), Q(18))); m.text = SMMonth(d.month); m.textColor = k.hot;
    NSInteger lead = ((d.weekday - d.day) % 7 + 7) % 7; CGFloat cw = Q(30), rh = Q(20);
    for (NSInteger i = -7; i < days; i++) {
        NSInteger slot = i < 0 ? i + 7 : i + lead, row = i < 0 ? 0 : slot / 7 + 1, c = slot % 7; BOOL today = i + 1 == d.day;
        UILabel *l = DFLabel(self, Q(13), UIFontWeightSemibold, CGRectMake(c * cw, Q(20) + row * rh, cw, rh)); l.textAlignment = NSTextAlignmentCenter; l.adjustsFontSizeToFitWidth = YES; l.text = i < 0 ? DFWeek()[i + 7] : [NSString stringWithFormat:@"%ld", (long)i + 1]; l.textColor = c == 0 || c == 6 ? k.soft : k.ink;
        if (today) { l.frame = CGRectMake(c * cw + (cw - Q(22)) / 2, Q(19) + row * rh, Q(22), Q(22)); l.backgroundColor = k.hot; l.textColor = k.bg; l.layer.cornerRadius = Q(11); l.clipsToBounds = YES; }
    }
}
@end

static CGFloat SMWeekSize(void) { return [L(@"日") length] > 1 ? 18 : 23; }   // 英文星期比較長
// 大月曆：紅色日期墊底，藍字用「色彩增值」疊上去，重疊處變深藍
@interface DFBigMonth : UIView
@property (nonatomic, strong) NSDate *now; @property (nonatomic, assign) BOOL night;
@end
@implementation DFBigMonth
- (void)put:(NSString *)s at:(CGPoint)c size:(CGFloat)z color:(UIColor *)k align:(int)al { NSDictionary *a = @{ NSFontAttributeName: [UIFont systemFontOfSize:z weight:UIFontWeightSemibold], NSForegroundColorAttributeName: k }; CGSize b = [s sizeWithAttributes:a]; [s drawAtPoint:CGPointMake(c.x - (al < 0 ? 0 : al > 0 ? b.width : b.width / 2), c.y - b.height / 2) withAttributes:a]; }
- (void)drawRect:(CGRect)r {
    CGContextRef g = UIGraphicsGetCurrentContext(); CGFloat W = self.bounds.size.width, H = self.bounds.size.height, x0 = Q(78), cw = (W - 2 * x0) / 6, y0 = QY(84), rh = Q(43.5);
    UIColor *bg = _night ? [UIColor blackColor] : DFC(236, 236, 236), *red = _night ? DFC(112, 20, 16) : DFC(255, 82, 82), *blue = _night ? DFC(255, 59, 48) : DFC(0, 98, 235), *pale = _night ? DFC(96, 22, 18) : DFC(173, 200, 236), *head = _night ? DFC(255, 59, 48) : DFC(255, 82, 82);
    [bg setFill]; CGContextFillRect(g, self.bounds); if (!_now) return;
    NSDateFormatter *fm = [NSDateFormatter new]; fm.locale = SMLocale(); fm.dateFormat = L(@"yyyy年M月");
    NSDateComponents *d = DFParts(_now); NSInteger lead = ((d.weekday - d.day) % 7 + 7) % 7; NSDate *first = [DFCal() dateByAddingUnit:NSCalendarUnitDay value:-(d.day - 1) - lead toDate:_now options:0];
    [self put:[NSString stringWithFormat:@"%ld", (long)d.day] at:CGPointMake(W / 2, H / 2 + Q(22)) size:Q(330) color:red align:0];
    [self put:[fm stringFromDate:_now] at:CGPointMake(x0 - Q(16), QY(38)) size:Q(24) color:head align:-1];
    [self put:[NSString stringWithFormat:@"%ld:%02ld", (long)d.hour, (long)d.minute] at:CGPointMake(W - x0 + Q(16), QY(38)) size:Q(24) color:head align:1];
    CGContextSetBlendMode(g, _night ? kCGBlendModeNormal : kCGBlendModeMultiply);
    for (int c = 0; c < 7; c++) [self put:DFWeek()[c] at:CGPointMake(x0 + c * cw, y0) size:Q(SMWeekSize()) color:blue align:0];
    for (int i = 0; i < 42; i++) {
        NSDateComponents *e = DFParts([DFCal() dateByAddingUnit:NSCalendarUnitDay value:i toDate:first options:0]); CGPoint c = CGPointMake(x0 + (i % 7) * cw, y0 + (i / 7 + 1) * rh); NSString *s = [NSString stringWithFormat:@"%ld", (long)e.day];
        if (e.month == d.month && e.day == d.day) { [blue setFill]; CGContextFillEllipseInRect(g, CGRectMake(c.x - Q(20), c.y - Q(20), Q(40), Q(40))); CGContextSaveGState(g); CGContextSetBlendMode(g, kCGBlendModeNormal); [self put:s at:c size:Q(25) color:_night ? bg : [UIColor whiteColor] align:0]; CGContextRestoreGState(g); }
        else [self put:s at:c size:Q(25) color:e.month == d.month ? blue : pale align:0];
    }
}
@end

@interface SMDuoFace : UIView <UIScrollViewDelegate>
@property (nonatomic, assign) BOOL night;
@property (nonatomic, copy) void (^onPlay)(void);
- (void)tick:(NSDate *)now;
- (void)setSong:(NSString *)title artist:(NSString *)artist art:(UIImage *)art playing:(BOOL)playing;
@end
@implementation SMDuoFace { UIScrollView *_sv; UIView *_p1, *_p3, *_dots, *_pill; DFDial *_d1, *_d3; DFMonth *_m1, *_m3; DFBigMonth *_big; UILabel *_week, *_day, *_title, *_artist, *_play, *_note; UIImageView *_art, *_icon; UIButton *_hit; NSInteger _shown, _min, _page; BOOL _playing, _hasArt; }
- (UIView *)page:(int)i { UIView *v = [[UIView alloc] initWithFrame:CGRectMake(i * self.bounds.size.width, 0, self.bounds.size.width, self.bounds.size.height)]; [_sv addSubview:v]; return v; }
- (DFDial *)dialOn:(UIView *)v { CGFloat d = Q(308); DFDial *x = [[DFDial alloc] initWithFrame:CGRectMake(v.bounds.size.width - d - Q(34), (v.bounds.size.height - d) / 2, d, d)]; [v addSubview:x]; return x; }
- (DFMonth *)monthOn:(UIView *)v { DFMonth *x = [[DFMonth alloc] initWithFrame:CGRectMake(Q(33), QY(201), Q(210), Q(160))]; [v addSubview:x]; return x; }
- (instancetype)initWithFrame:(CGRect)f {
    if ((self = [super initWithFrame:f])) {
        self.backgroundColor = [UIColor blackColor]; CGFloat W = f.size.width, H = f.size.height;
        _sv = [[UIScrollView alloc] initWithFrame:self.bounds]; _sv.pagingEnabled = YES; _sv.showsHorizontalScrollIndicator = NO; _sv.contentSize = CGSizeMake(W * 3, H); _sv.contentInsetAdjustmentBehavior = UIScrollViewContentInsetAdjustmentNever; _sv.delegate = self; [self addSubview:_sv];
        _p1 = [self page:0]; _week = DFLabel(_p1, Q(31), UIFontWeightSemibold, CGRectMake(Q(40), QY(30), Q(240), Q(40))); _day = DFLabel(_p1, Q(120), UIFontWeightSemibold, CGRectMake(Q(35), QY(56), Q(240), Q(136))); _m1 = [self monthOn:_p1]; _d1 = [self dialOn:_p1];
        UIView *p2 = [self page:1]; _big = [[DFBigMonth alloc] initWithFrame:p2.bounds]; [p2 addSubview:_big];
        _p3 = [self page:2]; _art = [[UIImageView alloc] initWithFrame:CGRectMake(Q(40), QY(30), Q(80), Q(80))]; _art.layer.cornerRadius = Q(5); _art.clipsToBounds = YES; [_p3 addSubview:_art];
        _note = DFLabel(_p3, Q(30), UIFontWeightSemibold, CGRectMake(Q(203), QY(26), Q(40), Q(34))); _note.textAlignment = NSTextAlignmentCenter; _note.text = @"♫\uFE0E";
        _title = DFLabel(_p3, Q(15), UIFontWeightSemibold, CGRectMake(Q(40), QY(114), Q(225), Q(19))); _artist = DFLabel(_p3, Q(14), UIFontWeightRegular, CGRectMake(Q(40), QY(132), Q(225), Q(18)));
        _pill = [[UIView alloc] initWithFrame:CGRectMake(Q(40), QY(156), Q(84), Q(30))]; _pill.layer.cornerRadius = Q(15); [_p3 addSubview:_pill];
        _icon = [[UIImageView alloc] initWithFrame:CGRectMake(Q(14), Q(8.5), Q(13), Q(13))]; _icon.contentMode = UIViewContentModeScaleAspectFit; [_pill addSubview:_icon]; _play = DFLabel(_pill, Q(15), UIFontWeightSemibold, CGRectMake(Q(34), 0, Q(50), Q(30)));
        _hit = [UIButton buttonWithType:UIButtonTypeCustom]; _hit.frame = CGRectMake(Q(30), QY(146), Q(110), Q(50)); _hit.accessibilityLabel = L(@"播放／暫停"); [_hit addTarget:self action:@selector(tapPlay) forControlEvents:UIControlEventTouchUpInside];
        [_hit addTarget:self action:@selector(down) forControlEvents:UIControlEventTouchDown]; [_hit addTarget:self action:@selector(up) forControlEvents:UIControlEventTouchUpInside | UIControlEventTouchUpOutside | UIControlEventTouchCancel]; [_p3 addSubview:_hit];
        _m3 = [self monthOn:_p3]; _d3 = [self dialOn:_p3];
        _dots = [[UIView alloc] initWithFrame:CGRectMake((W - Q(52)) / 2, H - Q(22), Q(52), Q(16))]; _dots.layer.cornerRadius = Q(8); _dots.backgroundColor = [UIColor colorWithWhite:0.35 alpha:0.45]; _dots.alpha = 0; _dots.userInteractionEnabled = NO; [self addSubview:_dots];
        for (int i = 0; i < 3; i++) { UIView *o = [[UIView alloc] initWithFrame:CGRectMake(Q(9 + i * 14), Q(5), Q(6), Q(6))]; o.layer.cornerRadius = Q(3); o.backgroundColor = [UIColor whiteColor]; [_dots addSubview:o]; }
        _page = MAX(0, MIN(2, [[NSUserDefaults standardUserDefaults] integerForKey:@"standbyPage"])); _sv.contentOffset = CGPointMake(_page * W, 0); [self mark];
        [self setSong:nil artist:nil art:nil playing:NO]; [self paint];
    }
    return self;
}
- (void)down { _pill.alpha = 0.5; }
- (void)up { [UIView animateWithDuration:0.2 animations:^{ self->_pill.alpha = 1; }]; }
- (void)tapPlay { if (self.onPlay) self.onPlay(); }
- (void)mark { for (int i = 0; i < 3; i++) _dots.subviews[i].alpha = i == _page ? 1 : 0.4; }
- (void)scrollViewDidScroll:(UIScrollView *)s { NSInteger p = MAX(0, MIN(2, llround(s.contentOffset.x / s.bounds.size.width))); if (p != _page) { _page = p; [self mark]; } }
- (void)scrollViewWillBeginDragging:(UIScrollView *)s { [_dots.layer removeAllAnimations]; _dots.alpha = 1; }
- (void)rest { [[NSUserDefaults standardUserDefaults] setInteger:_page forKey:@"standbyPage"]; [UIView animateWithDuration:0.4 delay:1.5 options:UIViewAnimationOptionAllowUserInteraction animations:^{ self->_dots.alpha = 0; } completion:nil]; }
- (void)scrollViewDidEndDecelerating:(UIScrollView *)s { [self rest]; }
- (void)scrollViewDidEndDragging:(UIScrollView *)s willDecelerate:(BOOL)d { if (!d) [self rest]; }
- (void)paint {
    UIColor *bg = [UIColor blackColor], *ink = _night ? DFC(255, 59, 48) : [UIColor whiteColor], *soft = _night ? DFC(120, 26, 22) : DFC(128, 128, 133), *hot = _night ? DFC(255, 59, 48) : DFC(255, 159, 10);
    UIColor *bg3 = _night ? bg : DFC(226, 170, 72), *ink3 = _night ? ink : DFC(18, 14, 8), *soft3 = _night ? soft : DFC(134, 97, 36), *hot3 = _night ? hot : DFC(250, 246, 236);
    DFInk a = { bg, ink, soft, hot }, b = { bg3, ink3, soft3, hot3 }; NSDate *now = [NSDate date];
    _p1.backgroundColor = bg; _p3.backgroundColor = bg3; [_d1 paint:a]; [_d3 paint:b]; _day.textColor = ink; _title.textColor = ink3; _artist.textColor = _night ? ink : DFC(92, 66, 24); _note.textColor = hot3;
    _pill.backgroundColor = _night ? DFC(52, 12, 10) : DFC(188, 137, 50); _play.textColor = _icon.tintColor = ink3; _art.backgroundColor = _night ? DFC(36, 8, 7) : DFC(188, 137, 50); _art.tintColor = soft3; _art.alpha = _night && _hasArt ? 0.35 : 1;
    _shown = 0; _min = -1; _big.night = _night; [self tick:now];
}
- (void)setNight:(BOOL)n { if (_night == n) return; _night = n; [self paint]; }
- (void)setSong:(NSString *)t artist:(NSString *)s art:(UIImage *)art playing:(BOOL)playing {
    _playing = playing; _hasArt = art != nil; _title.text = t.length ? t : L(@"沒有在播放"); _artist.text = s ?: @""; _play.text = playing ? L(@"暫停") : L(@"播放"); _icon.image = [SMGlyphImage(playing ? SMGlyphPause : SMGlyphPlay, Q(13), [UIColor blackColor]) imageWithRenderingMode:UIImageRenderingModeAlwaysTemplate];
    CGRect r = _pill.frame; r.size.width = Q(46) + ceil([_play.text sizeWithAttributes:@{ NSFontAttributeName: _play.font }].width); _pill.frame = r;
    _art.contentMode = art ? UIViewContentModeScaleAspectFill : UIViewContentModeCenter; _art.image = art ?: [SMGlyphImage(SMGlyphNote, Q(34), [UIColor blackColor]) imageWithRenderingMode:UIImageRenderingModeAlwaysTemplate]; _art.alpha = _night && art ? 0.35 : 1;
}
- (void)tick:(NSDate *)now {
    NSDateComponents *d = DFParts(now); [_d1 tick:d]; [_d3 tick:d];
    if (_min != d.hour * 60 + d.minute) { _min = d.hour * 60 + d.minute; _big.now = now; [_big setNeedsDisplay]; }
    NSInteger key = d.month * 100 + d.day; if (_shown == key) return;   // 換日才重畫
    _shown = key; NSString *wk = @[L(@"週日"), L(@"週一"), L(@"週二"), L(@"週三"), L(@"週四"), L(@"週五"), L(@"週六")][d.weekday - 1]; UIColor *ink = _night ? DFC(255, 59, 48) : [UIColor whiteColor], *soft = _night ? DFC(120, 26, 22) : DFC(128, 128, 133), *hot = _night ? DFC(255, 59, 48) : DFC(255, 159, 10), *bg = [UIColor blackColor];
    NSMutableAttributedString *s = [[NSMutableAttributedString alloc] initWithString:[NSString stringWithFormat:@"%@ %@", wk, SMMonth(d.month)]];
    [s addAttribute:NSForegroundColorAttributeName value:hot range:NSMakeRange(0, wk.length)]; [s addAttribute:NSForegroundColorAttributeName value:soft range:NSMakeRange(wk.length, s.length - wk.length)];
    _week.attributedText = s; _day.text = [NSString stringWithFormat:@"%ld", (long)d.day];
    UIColor *bg3 = _night ? bg : DFC(226, 170, 72), *ink3 = _night ? ink : DFC(18, 14, 8), *soft3 = _night ? soft : DFC(134, 97, 36), *hot3 = _night ? hot : DFC(250, 246, 236);
    NSInteger n = [DFCal() rangeOfUnit:NSCalendarUnitDay inUnit:NSCalendarUnitMonth forDate:now].length; [_m1 paint:(DFInk){ bg, ink, soft, hot } day:d count:n]; [_m3 paint:(DFInk){ bg3, ink3, soft3, hot3 } day:d count:n];
}
@end

@interface SMStandByVC : UIViewController
@property (nonatomic, strong, readonly) SMDuoFace *face;
@end
@implementation SMStandByVC { NSTimer *_timer; }
- (BOOL)prefersStatusBarHidden { return YES; }
- (BOOL)prefersHomeIndicatorAutoHidden { return YES; }
- (UIInterfaceOrientationMask)supportedInterfaceOrientations { return UIInterfaceOrientationMaskLandscape; }
- (void)viewDidLoad {
    [super viewDidLoad]; self.view.backgroundColor = [UIColor blackColor];
    _face = [[SMDuoFace alloc] initWithFrame:CGRectMake(0, 0, kW, kH)]; [self.view addSubview:_face];
    [self.view addGestureRecognizer:[[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(leave)]];   // 播放鍵是 UIButton，會先收到點擊
}
- (void)viewWillAppear:(BOOL)a { [super viewWillAppear:a]; [self tick]; _timer = [NSTimer scheduledTimerWithTimeInterval:1 target:self selector:@selector(tick) userInfo:nil repeats:YES]; }
- (void)viewDidDisappear:(BOOL)a { [super viewDidDisappear:a]; [_timer invalidate]; _timer = nil; }
- (void)leave { [self dismissViewControllerAnimated:YES completion:nil]; }
- (void)tick { [_face tick:[NSDate date]]; }
@end
#undef Q
#undef QY
#ifdef SM_NOLANG
#undef L
#endif
