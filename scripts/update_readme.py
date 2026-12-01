#!/usr/bin/env python3
"""regenerates the README day table by scanning day folders."""
import os, re, urllib.request

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
UA = {"User-Agent": "aoc-readme-bot"}

def day_title(year, day):
    try:
        req = urllib.request.Request(f"https://adventofcode.com/{year}/day/{day}", headers=UA)
        html = urllib.request.urlopen(req, timeout=15).read().decode()
        m = re.search(r"--- Day \d+: (.*?) ---", html)
        return m.group(1).strip() if m else None
    except Exception:
        return None

def scan():
    out = {}
    year_re = re.compile(r"^(20\d\d)$")
    day_re = re.compile(r"^day(\d+)$")
    def scan_dir(base, year):
        if not os.path.isdir(base):
            return
        for name in sorted(os.listdir(base)):
            m = day_re.match(name)
            if not m:
                continue
            day = int(m.group(1))
            d = os.path.join(base, name)
            if not os.path.isdir(d):
                continue
            entry = {}
            for f in sorted(os.listdir(d)):
                pm = re.match(r"part([12])\.(cpp|cc|cxx|kt|py|rs|c)$", f)
                if pm:
                    rel = os.path.relpath(os.path.join(d, f), REPO).replace(os.sep, "/")
                    entry["part" + pm.group(1)] = rel
            for cand in (os.path.join(REPO, "writeups", name + ".md"), os.path.join(d, "writeup.md")):
                if os.path.exists(cand):
                    entry["writeup"] = os.path.relpath(cand, REPO).replace(os.sep, "/")
                    break
            if entry:
                out.setdefault(year, {})[day] = entry
    found_year_folder = False
    for name in sorted(os.listdir(REPO)):
        if year_re.match(name) and os.path.isdir(os.path.join(REPO, name)):
            scan_dir(os.path.join(REPO, name), int(name))
            found_year_folder = True
    if not found_year_folder:
        yf = os.path.join(REPO, ".aoc-year")
        if os.path.exists(yf):
            scan_dir(REPO, int(open(yf).read().strip()))
    return out

def table(year, days):
    total = sum(("part1" in e) + ("part2" in e) for e in days.values())
    lines = [
        f"## [{year}](https://adventofcode.com/{year}) — {total}⭐",
        "",
        "| Day | Problem | Stars | Part 1 | Part 2 | Notes |",
        "| :-: | ------- | :---: | :----: | :----: | :---: |",
    ]
    for day in sorted(days):
        e = days[day]
        title = day_title(year, day) or "?"
        link = f"https://adventofcode.com/{year}/day/{day}"
        stars = "⭐" * (("part1" in e) + ("part2" in e))
        def cell(part):
            if part not in e:
                return "-"
            ext = e[part].rsplit(".", 1)[-1]
            return f"[{ext}]({e[part]})"
        notes = f"[📝]({e['writeup']})" if "writeup" in e else "-"
        lines.append(f"| {day:02d} | [{title}]({link}) | {stars} | {cell('part1')} | {cell('part2')} | {notes} |")
    lines.append("")
    return "\n".join(lines)

def main():
    data = scan()
    if not data:
        print("no solutions found")
        return
    block = "\n".join(table(y, data[y]) for y in sorted(data, reverse=True))
    path = os.path.join(REPO, "README.md")
    cur = open(path, encoding="utf-8").read() if os.path.exists(path) else ""
    start, end = "<!-- TABLE-START -->", "<!-- TABLE-END -->"
    if start in cur and end in cur:
        pre = cur[:cur.index(start) + len(start)]
        post = cur[cur.index(end):]
        new = pre + "\n\n" + block + "\n" + post
    else:
        new = cur.rstrip() + f"\n\n{start}\n\n{block}\n{end}\n"
    if new != cur:
        open(path, "w", encoding="utf-8").write(new)
        print("README updated")
    else:
        print("README unchanged")

if __name__ == "__main__":
    main()
