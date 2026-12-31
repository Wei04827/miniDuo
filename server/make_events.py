#!/usr/bin/env python3
"""產生假的行程檔 events.json。真的要用時，讓自己的電腦定時把行事曆轉成同樣格式，再用 scp 送到 iPad。
  python3 server/make_events.py > events.json
  python3 server/make_events.py en > events.json      # English sample"""
import datetime as d, json, sys, time
day = d.datetime.now().replace(hour=0, minute=0, second=0, microsecond=0)
rows = [(0, 14, 1.5, "剪輯進度會議", "線上", 0x0A84FF, False), (0, 19, 2, "晚餐", "巷口小館", 0xFF9F0A, False), (1, 10, 1, "牙醫", "", 0xFF453A, False),
        (2, 0, 24, "截稿日", "", 0xBF5AF2, True), (4, 15, 2, "看展", "美術館", 0x30D158, False), (-3, 9, 1, "晨跑", "河濱", 0x30D158, False)]
EN = {"剪輯進度會議": "Edit review", "線上": "Online", "晚餐": "Dinner", "巷口小館": "Corner Bistro", "牙醫": "Dentist", "截稿日": "Deadline", "看展": "Exhibition", "美術館": "Art museum", "晨跑": "Morning run", "河濱": "Riverside", "範例": "Sample"}
tr = lambda t: EN.get(t, t) if sys.argv[1:] == ["en"] else t
ev = []
for off, h, n, t, loc, col, whole in rows:
    s = (day + d.timedelta(days=off, hours=h)).timestamp()
    ev.append({"t": tr(t), "loc": tr(loc), "note": "", "cal": tr("範例"), "all": whole, "s": s, "e": s + n * 3600, "col": col})
print(json.dumps({"at": time.time(), "ev": ev}, ensure_ascii=False, indent=1))
