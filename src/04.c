#include <string.h>

#include "defs.h"

static constexpr unsigned char raw[] = {
#embed "../data/04.txt" suffix(, '\n', )
    // #embed "../data/04-test.txt" suffix(, '\n', )
    0
};

static int64_t kfind(const char *p, int len) {
    for (int k = 1; k <= len; k++) {
        char slot[sizeof raw] = {0};
        bool ok = true;
        for (int i = 0; i < len; i++) {
            if (p[i] == '?') // tells us nothing, move on
                continue;
            if (slot[i % k] == 0) // this position in the key hasn't been recorded yet so record this p
                slot[i % k] = p[i];
            else if (slot[i % k] != p[i]) {
                // This position in the key has been recorded and doesn't match so not ok
                ok = false;
                break;
            }
        }
        if (ok) {
            return k;
        }
    }
    return 0;
}

int64_t ch0401() {
    char *p = (char *) raw;
    int64_t instructions = 0;
    while (*p) {
        char *end = strchr(p, '\n');
        const int len = (int) (end - p);
        instructions += kfind(p, len);

        p = end;
        p++;
    }
    return instructions;
}

int64_t ch0402() {
    char *p = (char *) raw;
    char q[sizeof raw];
    int len = 0;
    for (size_t i = 0; i < sizeof raw-1; i++) {
        if (p[i] == '\n') continue;
        q[len] = p[i];
        len++;
    }
    int64_t instructions = kfind(q, len);
    return instructions;
}
