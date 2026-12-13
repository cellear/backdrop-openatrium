#!/usr/bin/env bash
# Rebuild a theme's CSS from its scss/ sources with Dart Sass.
#
# Usage: themes/build/build-css.sh <theme dir> [out dir]
#   e.g. themes/build/build-css.sh themes/oa_basetheme
#
# Needs Node: run `npm install` in themes/build/ first (it pins
# bootstrap-sass 3.4.1, font-awesome 4.4.0 and compass-mixins, the D7 bower
# dependencies). Writes <theme>/assets/css/<name>.css for every top-level
# scss file except colorizer.scss (a colorizer module template; the shipped
# assets/css/colorizer.css is used as is). Replaces D7's gulp + gulp-sass-glob
# build: glob imports ("@import "dir/**/*";") are expanded first.
set -euo pipefail
BUILD="$(cd "$(dirname "$0")" && pwd)"
THEME="$(cd "$1" && pwd)"; N="$BUILD/node_modules"; OUT="${2:-$THEME/assets/css}"
TMP=$(mktemp -d); cp -r "$THEME/scss" "$TMP/"
# Expand gulp-sass-glob style "@import "dir/**/*";" into explicit imports.
python3 -I - "$TMP/scss" <<'PY'
import sys,os,re,glob
root=sys.argv[1]
for dp,_,fs in os.walk(root):
  for f in fs:
    if not f.endswith('.scss'): continue
    p=os.path.join(dp,f); s=open(p).read()
    def rep(m):
      d=m.group(1); base=os.path.join(dp,d)
      files=sorted(glob.glob(os.path.join(base,'**','*.scss'),recursive=True))
      out=[]
      for x in files:
        rel=os.path.relpath(x,dp)[:-5]
        rel=re.sub(r'(^|/)_',r'\1',rel)
        out.append('@import "%s";'%rel)
      return '\n'.join(out)
    s2=re.sub(r'@import\s+"([^"*]+)/\*\*/\*";',rep,s)
    if s2!=s: open(p,'w').write(s2)
PY
mkdir -p "$OUT"
for f in "$TMP"/scss/*.scss; do
  b=$(basename "$f" .scss); [ "${b:0:1}" = _ ] && continue; [ "$b" = colorizer ] && continue
  npx --prefix "$(dirname "$N")" sass --no-source-map --style=expanded --quiet \
    --load-path="$N/bootstrap-sass/assets/stylesheets" --load-path="$N/font-awesome/scss" \
    --load-path="$N/compass-mixins/lib" "$f" "$OUT/$b.css"
done
rm -rf "$TMP"
