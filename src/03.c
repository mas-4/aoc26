#include "defs.h"

static constexpr unsigned char raw[] = {
    #embed "../data/03.txt" suffix(, )
// #embed "../data/03-test.txt" suffix(, )
    0
};

static unsigned char forest[sizeof raw] = {0};
static size_t LEN = 0;
static size_t X = 0;
static size_t Y = 0;


static void parse() {
    static bool done = false;
    if (done) return;
    done = true;
    const unsigned char *p = raw;
    size_t i = 0;
    while (*p) {
        switch (*p) {
            case '.':
                break;
            case '#':
                forest[i] = 1;
                break;
            case '\n':
                if (X == 0) X = i;
                i--;
                break;
            default:
                break;
        }
        p++;
        i++;
    }
    LEN = i;
    Y = i / X;
}

int64_t ch0301() {
    parse();
    size_t squares = 0;
    for (size_t y = 0; y < Y; y++) { // row
        for (size_t x = 0; x < X; x++) { // col
            if (!forest[y*X+x]) continue;
            for (size_t i = x+1; i < X; i++) {
                // got one, look right
                if (!forest[y*X+i]) continue;
                size_t side = i - x;
                if (y+side>=Y) continue; // not enough room
                squares += forest[(y+side)*X+x] && forest[(y+side)*X+x+side];

            }
        }
    }
    return squares;
}

int64_t ch0302() {
    return 0;
}
