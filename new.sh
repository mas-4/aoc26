#!/usr/bin/env bash
# ./new.sh 2  ->  src/02.c, data/02.txt, data/02-test.txt, and the 02 lines in
#                 CMakeLists.txt, defs.h and main.c
set -euo pipefail
cd "$(dirname "$0")"

nn=$(printf %02d "$((10#${1:?usage: ./new.sh <day>}))")
[[ -e src/$nn.c ]] && { echo "src/$nn.c already exists"; exit 1; }

cat > "src/$nn.c" <<EOF
#include "defs.h"

static constexpr unsigned char raw[] = {
    // #embed "../data/$nn.txt" suffix(, )
#embed "../data/$nn-test.txt" suffix(, )
    0
};

static void parse() {
    static bool done = false;
    if (done) return;
    done = true;
    const unsigned char *p = raw;
}

int64_t ch${nn}01() {
    char *p = (char *) raw;
    (void) p;
    return 0;
}

int64_t ch${nn}02() {
    return 0;
}
EOF

touch "data/$nn.txt" "data/$nn-test.txt"

# Insert text after the last line matching a pattern.
after_last() { # file pattern text
    awk -v pat="$2" -v text="$3" '
        { lines[NR] = $0; if ($0 ~ pat) last = NR }
        END { for (i = 1; i <= NR; i++) { print lines[i]; if (i == last) print text } }
    ' "$1" > "$1.tmp" && mv "$1.tmp" "$1"
}

sed -i "s|^\([[:space:]]*\)src/main.c)|\1src/$nn.c\n&|" CMakeLists.txt
after_last src/defs.h '^int64_t ch' "int64_t ch${nn}01();
int64_t ch${nn}02();"
after_last src/main.c 'printf[(]' "    printf(\"$nn-01: %\" PRId64 \"\\\\n\", ch${nn}01());
    printf(\"$nn-02: %\" PRId64 \"\\\\n\", ch${nn}02());"

echo "created src/$nn.c, data/$nn.txt, data/$nn-test.txt; updated CMakeLists.txt, defs.h, main.c"
