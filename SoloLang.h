// 介面語言：跟著 iPad 的系統語言走。程式裡的中文原文就是 key，中文系統直接用；其他語言查 <語言>.lproj/Localizable.strings，沒有那個語言就用英文
// 要加新的語言：複製 en.lproj 改名（例如 ja.lproj），翻譯等號右邊就好，不用改程式
static NSBundle *SMLangBundle(void) {
    static NSBundle *b; static dispatch_once_t o;
    dispatch_once(&o, ^{
        NSString *l = [NSBundle mainBundle].preferredLocalizations.firstObject ?: @"en"; if ([l hasPrefix:@"zh"]) return;
        b = [NSBundle bundleWithPath:[[NSBundle mainBundle] pathForResource:l ofType:@"lproj"] ?: @""];
    });
    return b;
}
// 句子都寫 iPad，iPhone 版顯示時才換掉，語言檔不用兩份
static NSString *SMOwn(NSString *s) {
#ifdef SM_PHONE
    return [s stringByReplacingOccurrencesOfString:@"iPad" withString:@"iPhone"];
#else
    return s;
#endif
}
static NSString *L(NSString *zh) { NSBundle *b = SMLangBundle(); return SMOwn(b ? [b localizedStringForKey:zh value:zh table:nil] : zh); }
// 有數量的句子：剛好是 1 的時候，先找加了「#1」的那一句（1 day／2 days）
static NSString *LN(NSString *zh, NSInteger n) { NSBundle *b = SMLangBundle(); if (!b) return SMOwn(zh); return n == 1 ? SMOwn([b localizedStringForKey:[zh stringByAppendingString:@"#1"] value:L(zh) table:nil]) : L(zh); }
static NSLocale *SMLocale(void) { return [NSLocale localeWithLocaleIdentifier:L(@"zh_TW")]; }
static NSString *SMMonth(NSInteger m) { return L([NSString stringWithFormat:@"%ld月", (long)m]); }   // 窄的地方用，1月／Jan
static BOOL SMZh(void) { return !SMLangBundle(); }
