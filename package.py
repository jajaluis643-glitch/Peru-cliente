#!/usr/bin/env python3
import pathlib
import shutil
import sys
import zipfile

build_dir = pathlib.Path(sys.argv[1] if len(sys.argv) > 1 else "build")
so = build_dir / "package" / "libperu_client.so"
manifest = pathlib.Path("manifest.json")
out_dir = pathlib.Path("dist")
out_dir.mkdir(exist_ok=True)
out = out_dir / "peru-client.levipack"

if not so.is_file():
    raise SystemExit(f"Missing compiled library: {so}")
if not manifest.is_file():
    raise SystemExit("Missing manifest.json")

with zipfile.ZipFile(out, "w", compression=zipfile.ZIP_DEFLATED) as z:
    z.write(manifest, "manifest.json")
    z.write(so, "libperu_client.so")

print(f"Packaged: {out}")
