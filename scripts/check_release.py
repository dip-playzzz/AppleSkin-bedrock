"""Fail unless the versions that must agree for a LeviMC / lip release do agree.

Usage: python scripts/check_release.py [TAG]     (TAG like v1.2.1; optional)
"""
import json
import re
import sys
import tomllib
from pathlib import Path

root = Path(__file__).resolve().parent.parent
lip = tomllib.loads((root / "lip.toml").read_text(encoding="utf-8"))
versions = {
    "lip.toml": lip["version"],
    "manifest.json": json.loads((root / "manifest.json").read_text(encoding="utf-8"))["version"],
    "levimod.json": json.loads((root / "levimod.json").read_text(encoding="utf-8"))["version"],
    "xmake.lua": re.search(r'set_version\("([^"]+)"\)', (root / "xmake.lua").read_text(encoding="utf-8")).group(1),
    "Build.hpp": re.search(r'Version = "([^"]+)"', (root / "include/appleskin/Build.hpp").read_text(encoding="utf-8")).group(1),
}
if len(sys.argv) > 1:
    versions["tag"] = sys.argv[1].removeprefix("v")
for name, value in versions.items():
    print(f"{name:14} {value}")
if len(set(versions.values())) != 1:
    sys.exit("version mismatch: every file above must carry the same version (the tag is vX.Y.Z)")
asset = lip["variants"][""][0]["assets"][0]
if asset["type"] != "mcmod" or not asset["urls"][0].endswith("/v{{version}}/AppleSkin.mcmod"):
    sys.exit("lip.toml must point at AppleSkin.mcmod on the v{{version}} release")
if not lip["id"].startswith("github.com/") or not lip["info"]["logo"].startswith("https://raw.githubusercontent.com/"):
    sys.exit("lip.toml id/logo look wrong")
print("release metadata consistent")
