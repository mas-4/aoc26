#include "defs.h"

static constexpr unsigned char raw[] = {
    #embed "../data/01.txt" suffix(, )
    // #embed "../data/01-test.txt" suffix(, )
    0
};

static int count[1000];


static void parse() {
    static bool done = false;
    if (done) return;
    done = true;

    char *p = (char *) raw;
    while (*p) {
        char *end;
        const int64_t n = strtoll(p, &end, 10);
        if (end == p) { p++; continue; }
        count[n]++;
        p = end;
    }
}

int64_t ch0101() {
    parse();
    int64_t best[3] = {0, 0, 0};
    int64_t bcounts[3] = {0, 0, 0};
    for (size_t i = 0; i < 1000; i++) {
        for (size_t j = 0; j < 3; j++) {
            if (count[i] > bcounts[j]) {
                for (size_t k = 2; k > j; k--) {
                    bcounts[k] = bcounts[k-1];
                    best[k] = best[k-1];
                }
                best[j] = (int)i;
                bcounts[j] = count[i];
                break;
            }
        }
    }

    return best[0] * best[1] * best[2];
}

int64_t ch0102() {
    parse();
    int64_t best[3] = {0, 0, 0};
    int64_t bcounts[3] = {1000, 1000, 1000};
    for (size_t i = 0; i < 1000; i++) {
        for (size_t j = 0; j < 3; j++) {
            if (count[i] != 0 && count[i] < bcounts[j]) {
                for (size_t k = 2; k > j; k--) {
                    bcounts[k] = bcounts[k-1];
                    best[k] = best[k-1];
                }
                best[j] = (int)i;
                bcounts[j] = count[i];
                break;
            }
        }
    }
    return best[0] * best[1] * best[2];
}
