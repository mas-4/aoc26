#include "defs.h"

static constexpr unsigned char raw[] = {
    #embed "../data/03.txt" suffix(, )
// #embed "../data/03-test.txt" suffix(, )
    0
};

static unsigned char forest[sizeof raw] = {0};
static int X = 0;
static int Y = 0;


static void parse() {
    static bool done = false;
    if (done) return;
    done = true;
    const unsigned char *p = raw;
    int i = 0;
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
    Y = i / X;
}

int64_t ch0301() {
    parse();
    int squares = 0;
    for (int y = 0; y < Y; y++) { // row
        for (int x = 0; x < X; x++) { // col
            if (!forest[y*X+x]) continue;
            for (int i = x+1; i < X; i++) {
                // got one, look right
                if (!forest[y*X+i]) continue;
                const int side = i - x;
                if (y+side>=Y) continue; // not enough room
                squares += forest[(y+side)*X+x] && forest[(y+side)*X+x+side];

            }
        }
    }
    return (int64_t)squares;
}

int64_t ch0302() {
    parse();
    int squares = 0;
    for (int y = 0; y < (int)Y; y++) { // row
        for (int x = 0; x < (int)X; x++) { // col
            if (!forest[y*X+x]) continue;
            for (int yy = y; yy < (int)Y; yy++) {
                for (int xx = x+1; xx < (int)X; xx++) {
                    if (!forest[yy*X+xx]) continue;
                    const int dx = -(yy - y);
                    const int dy = xx - x;
                    if (!(x+dx>=0 && yy+dy<(int)Y)) continue;
                    squares += forest[(y+dy) * X + x+dx] && forest[(yy+dy) * X + xx+dx];
                }
            }
        }
    }
    return (int64_t)squares;
}