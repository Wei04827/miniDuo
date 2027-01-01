// 把這台 Mac 上的原廠 App 圖示輸出到 icons/local/，自己編譯時會一起包進去，iPad／iPhone 上就是新版的樣子。
// 用法：swift icons/export_mac_icons.swift        要 macOS 26 以上，圖示才是新版玻璃樣式
// 這些圖屬於 Apple，只給自己的裝置用：icons/local/ 不進 git，--deb 也不會包。Mac 上沒有的 App 會照舊讀裝置裡的圖示
import AppKit
let apps = [
    "Notes": ["com.apple.mobilenotes"], "Photos": ["com.apple.mobileslideshow"], "System Settings": ["com.apple.Preferences"], "Reminders": ["com.apple.reminders"],
    "App Store": ["com.apple.AppStore"], "Safari": ["com.apple.mobilesafari"], "Music": ["com.apple.Music"], "Messages": ["com.apple.MobileSMS"], "Phone": ["com.apple.mobilephone"],
    "FaceTime": ["com.apple.facetime"], "Mail": ["com.apple.mobilemail"], "Maps": ["com.apple.Maps"], "Weather": ["com.apple.weather"], "Home": ["com.apple.Home"],
    "FindMy": ["com.apple.findmy", "com.apple.mobileme.fmip1"], "Shortcuts": ["com.apple.shortcuts"], "Books": ["com.apple.iBooks"], "Podcasts": ["com.apple.podcasts"],
    "VoiceMemos": ["com.apple.VoiceMemos"], "Contacts": ["com.apple.MobileAddressBook"], "Calculator": ["com.apple.calculator"], "News": ["com.apple.news"],
    "Tips": ["com.apple.tips"], "TV": ["com.apple.tv"], "Stocks": ["com.apple.stocks"],
]
let fm = FileManager.default, out = URL(fileURLWithPath: #filePath).deletingLastPathComponent().appendingPathComponent("local")
try! fm.createDirectory(at: out, withIntermediateDirectories: true)
let side = 204, k = CGFloat(side) / 824   // 1024 的畫布上，圖示本體是中間的 824
var done = 0
for (name, ids) in apps {
    guard let p = ["/System/Applications/", "/System/Volumes/Preboot/Cryptexes/App/System/Applications/", "/Applications/"].map({ $0 + name + ".app" }).first(where: { fm.fileExists(atPath: $0) }) else { continue }
    let r = NSBitmapImageRep(bitmapDataPlanes: nil, pixelsWide: side, pixelsHigh: side, bitsPerSample: 8, samplesPerPixel: 4, hasAlpha: true, isPlanar: false, colorSpaceName: .deviceRGB, bytesPerRow: 0, bitsPerPixel: 0)!
    NSGraphicsContext.saveGraphicsState(); NSGraphicsContext.current = NSGraphicsContext(bitmapImageRep: r); NSGraphicsContext.current!.imageInterpolation = .high
    NSWorkspace.shared.icon(forFile: p).draw(in: NSRect(x: -100 * k, y: -100 * k, width: 1024 * k, height: 1024 * k)); NSGraphicsContext.restoreGraphicsState()
    let png = r.representation(using: .png, properties: [:])!
    for i in ids { try! png.write(to: out.appendingPathComponent("ic_" + i.replacingOccurrences(of: ".", with: "_").replacingOccurrences(of: "-", with: "_") + "@2x.png")) }
    done += 1
}
print("輸出 \(done) 個圖示到 \(out.path)")
