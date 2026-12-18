"""Read-only integrity and project metadata check."""
from pathlib import Path
from hashlib import sha256
from configparser import ConfigParser

root = Path(__file__).resolve().parents[1]
seen = set()
for line in (root / "SOURCE-SHA256SUMS").read_text(encoding="utf-8").splitlines():
    digest, name = line.split("  ", 1)
    rel = Path(name)
    if rel.is_absolute() or ".." in rel.parts or name in seen:
        raise SystemExit("Invalid source manifest")
    seen.add(name)
    path = root / rel
    if not path.is_file() or path.is_symlink() or sha256(path.read_bytes()).hexdigest() != digest:
        raise SystemExit(f"FAIL: {name}")
cfg = ConfigParser(interpolation=None)
cfg.read(root / "platformio.ini", encoding="utf-8")
assert cfg["env:esp32dev"]["board"] == "esp32dev"
assert cfg["env:esp32dev"]["framework"] == "arduino"
print(f"PASS: {len(seen)} original files verified; PlatformIO configuration parsed.")
print("No firmware compiled, executed or flashed.")
