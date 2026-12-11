#include "defs.h"

static constexpr unsigned char raw[] = {
    #embed "../data/06.txt" suffix(, )
// #embed "../data/06-test.txt" suffix(, )
    0
};

static int64_t map[3000][4] = {0};
static unsigned char degree[3000];

static void link(const int64_t a, const int64_t b) {
    map[a][degree[a]++] = b;
}

static void parse() {
    static bool done = false;
    if (done) return;
    done = true;

    const char *p = (const char*)raw;
    char* end;
    int64_t key = 0;
    while (*p) {
        const int64_t n = strtol(p, &end, 10);
        if (*end == '-') key = n;
        else { link(key, n); link(n, key); }
        if (!*end) break;
        p = end + 1;  // step over separators
    }
}


int64_t ch0601() {
    parse();
    bool seen[3000] = {0};
    int64_t q[10000];
    size_t top = 0, bot = 0;

    for (size_t i = 0; i < 3000; i++) {
        if (degree[i] >= 4) continue;
        seen[i] = true;
        q[top++] = (int64_t)i;
    }

    int64_t last = 0;
    while (top > bot) {
        const int64_t cur = q[bot++];
        last = cur;
        for (size_t i = 0; i < degree[cur]; i++) {
            const int64_t nb = map[cur][i];
            if (seen[nb]) continue;
            seen[nb] = true;
            q[top++] = nb;
        }
    }
    return last;
}

int64_t ch0602() {
    return 0;
}
