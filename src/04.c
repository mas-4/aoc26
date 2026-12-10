#include <string.h>

#include "defs.h"

static constexpr unsigned char raw[] = {
    #embed "../data/04.txt" suffix(, )
// #embed "../data/04-test.txt" suffix(, )
    0
};


int64_t ch0401() {
    char *p = (char *) raw;
    int64_t instructions = 0;
    while (*p) {
        char *end = strchr(p, '\n');
        const int len = (int)(end-p);
        for (int k=1; k<=len; k++) {
            char slot[256] = {0};
            bool ok = true;
            for (int i=0; i<len; i++) {
                if (p[i] == '?') // tells us nothing, move on
                    continue;
                if (slot[i%k]==0) // this position in the key hasn't been recorded yet so record this p
                    slot[i%k] = p[i];
                else if (slot[i%k] != p[i]) { // This position in the key has been recorded and doesn't match so not ok
                    ok = false;
                    break;
                }
            }
            if (ok) {
                instructions += k;
                break;
            }
        }

        p=end;
        p++;
    }
    return instructions;
}

int64_t ch0402() {
    return 0;
}
