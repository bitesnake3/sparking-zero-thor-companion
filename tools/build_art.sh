#!/bin/sh
# v0.40 art build (Linux VM): record every companion picture as drawing steps, replace game text with references into
# the game's own tables, pack and embed the steps in the module, rebuild the Android module.
# Needs (build machine only, never shipped): companion/gameart (fonts + textures from the user's game, for recording),
# ~/private/locres_all.json (the game's Game/Data/Event text, for finding references), NDK, Eden source.
set -e
P="$(cd "$(dirname "$0")/.." && pwd)"
W="$HOME/comp2"
cp "$P"/companion/*.py "$W"/
mkdir -p "$W/rpil" "$W/data" && cp "$P/companion/rpil/__init__.py" "$W/rpil/" && cp "$P"/companion/data/* "$W/data/"
cd "$W"
rm -rf pkg/dualscreen/art && mkdir -p pkg/dualscreen/art/d pkg/dualscreen/art/e pkg/dualscreen/art/n pkg/dualscreen/art/o
python3 record.py
python3 validate.py
python3 recipe_text.py "$HOME/private/locres_all.json"
python3 recipe_bin.py recipes/recipes.json.gz recipes/art_recipes.bin
python3 - <<'PY'
import json, re
names = set(open('recipes/art_recipes.bin.names').read().split())
m = open('pkg/dualscreen/manifest.json').read()
missing = []
for ref in set(re.findall(r'"module:sz:art/([^"]+)"', m)):
    if '%d' in ref:
        rx = re.compile('^' + re.escape(ref).replace('%d', r'-?\d+') + '$')
        if not any(rx.match(n) for n in names): missing.append(ref)
    elif ref not in names:
        missing.append(ref)
print('manifest pictures without a recipe:', missing or 'none')
assert not missing
PY
python3 recipe_bin.py --header recipes/art_recipes.bin "$P/module/art_recipes_gen.h"
cd "$P/module" && NDK="$HOME/android-ndk-r27c" EDEN_SRC="$HOME/eden-src" sh build-android.sh
ls -la "$P/module/out/010035F022078000.so"
