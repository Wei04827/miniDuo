#!/usr/bin/env python3
"""檢查語言檔：每一句都有翻、沒有多的、%@ %d 的數量和型別跟原文一樣。build_and_install.sh 會自動跑。"""
import glob, os, re, subprocess, sys, json

os.chdir(os.path.dirname(os.path.abspath(__file__)))
src = "".join(open(f, encoding="utf-8").read() for f in ["miniDuo.m"] + sorted(glob.glob("Solo*.h")))
unq = lambda s: s.replace("\\n", "\n").replace('\\"', '"').replace("\\\\", "\\")
one = {unq(k) for k in re.findall(r'\bL\(@"((?:\\.|[^"\\])*)"', src)}
many = {unq(k) for k in re.findall(r'\bLN\(@"((?:\\.|[^"\\])*)"', src)}
extra = {f"{m}月" for m in range(1, 13)} | {"全部", "剪輯", "動態", "平面", "攝影", "手作"}   # 程式用變數查的
need = one | many | extra


def spec(s):
    out = []
    for i, (pos, t) in enumerate(re.findall(r"%(?:(\d+)\$)?(@|l?[du])", s.replace("%%", "")), 1): out.append((int(pos or i), t))
    return sorted(out)


bad = 0
for f in sorted(glob.glob("*.lproj/Localizable.strings")):
    r = subprocess.run(["plutil", "-convert", "json", "-o", "-", f], capture_output=True, text=True)
    if r.returncode: print(f"{f}：格式錯誤 {r.stdout}{r.stderr}"); bad += 1; continue
    t = json.loads(r.stdout)
    raw = re.findall(r'^"((?:\\.|[^"\\])*)" *=', open(f, encoding="utf-8").read(), re.M)
    msg = [f"沒翻：{k!r}" for k in need - t.keys()] + [f"用不到：{k!r}" for k in t.keys() - need - {k + "#1" for k in many}]
    msg += [f"格式符號不同：{k!r} → {v!r}" for k, v in t.items() if spec(k) != spec(v)] + [f"重複：{k}" for k in {x for x in raw if raw.count(x) > 1}]
    for m in msg: print(f"{f}：{m}")
    bad += len(msg)
    if not msg: print(f"{f}：{len(t)} 句，沒有問題")
sys.exit(1 if bad else 0)
