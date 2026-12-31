#!/usr/bin/env python3
"""把編好的 miniDuo.app 包成 .deb，只用 Python 標準函式庫（不用另外裝 dpkg）。
  python3 make_deb.py build/miniDuo.app      # 平常由 build_and_install.sh --deb 呼叫"""
import io, os, plistlib, sys, tarfile

app = sys.argv[1].rstrip("/")
info = plistlib.load(open(os.path.join(app, "Info.plist"), "rb"))
ver, pkg = info["CFBundleShortVersionString"], info["CFBundleIdentifier"]
if os.path.exists(os.path.join(app, "config.json")):
    sys.exit("error: App 裡有你自己的 config.json，不能包進安裝檔。用 build_and_install.sh --deb 重編")
if b"/tmp/miniduo_%@.png" in open(os.path.join(app, info["CFBundleExecutable"]), "rb").read():
    sys.exit("error: 這是存截圖的測試版，不能包成安裝檔")

files = [(os.path.join(r, f), os.path.relpath(os.path.join(r, f), app)) for r, _, fs in os.walk(app) for f in sorted(fs) if f != ".DS_Store"]
size = sum(os.path.getsize(p) for p, _ in files) // 1024 + 1
CONTROL = f"""Package: {pkg}
Name: miniDuo
Version: {ver}
Architecture: iphoneos-arm
Section: Utilities
Priority: optional
Installed-Size: {size}
Depends: firmware (>= 12.0), uikittools
Maintainer: Wei <141242202+Wei04827@users.noreply.github.com>
Author: Wei
Homepage: https://github.com/Wei04827/miniDuo
Description: Desk console for a jailbroken iPad mini 2 (iOS 12)
 Launcher with widgets, control center, second display for your Mac,
 and hooks for your own home server. Interface in Traditional Chinese.
"""
APP = "/Applications/miniDuo.app"
POSTINST = f"#!/bin/sh\nuicache -p {APP} || true\nexit 0\n"
PRERM = "#!/bin/sh\nkillall miniDuo 2>/dev/null\nexit 0\n"
POSTRM = f'#!/bin/sh\n[ "$1" = remove ] || [ "$1" = purge ] || exit 0\nuicache -u {APP} || true\nexit 0\n'   # 設定和排版留著，重裝還在


def tar(dirs, items):
    out = io.BytesIO()
    with tarfile.open(fileobj=out, mode="w:gz", format=tarfile.GNU_FORMAT) as t:
        def put(name, mode, data=None):
            i = tarfile.TarInfo(name); i.mode, i.uname, i.gname = mode, "root", "wheel"
            i.mtime = int(os.environ.get("SOURCE_DATE_EPOCH", os.path.getmtime(app)))
            if data is None: i.type = tarfile.DIRTYPE; t.addfile(i)
            else: i.size = len(data); t.addfile(i, io.BytesIO(data))
        for d in dirs: put(d, 0o755)
        for n, m, b in items: put(n, m, b)
    return out.getvalue()


control = tar(["./"], [("./control", 0o644, CONTROL.encode()), ("./postinst", 0o755, POSTINST.encode()), ("./prerm", 0o755, PRERM.encode()), ("./postrm", 0o755, POSTRM.encode())])
dirs = ["./", "./Applications/", f".{APP}/"] + sorted({f".{APP}/{os.path.dirname(n)}/" for _, n in files if os.path.dirname(n)})
data = tar(dirs, [(f".{APP}/{n}", 0o755 if n == info["CFBundleExecutable"] else 0o644, open(p, "rb").read()) for p, n in files])

out = os.path.join(os.path.dirname(app) or ".", f"{pkg}_{ver}_iphoneos-arm.deb")
with open(out, "wb") as f:
    f.write(b"!<arch>\n")
    for n, b in (("debian-binary", b"2.0\n"), ("control.tar.gz", control), ("data.tar.gz", data)):
        f.write(f"{n:<16}{0:<12}{0:<6}{0:<6}{'100644':<8}{len(b):<10}`\n".encode() + b + (b"\n" if len(b) % 2 else b""))
print(f"安裝檔：{out}（{os.path.getsize(out) // 1024} KB）")
