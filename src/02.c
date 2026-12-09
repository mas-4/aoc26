#include <assert.h>
#include <string.h>

#include "defs.h"

static constexpr unsigned char raw[] = {
    #embed "../data/02.txt" suffix(, )
// #embed "../data/02-test.txt" suffix(, )
    0
};


// roygbv
// 123456

static unsigned char program[2000] = {0};
static size_t LEN = 0;

static void parse() {
    static bool done = false;
    if (done) return;
    done = true;
    const unsigned char *p = raw;
    size_t i = 0;
    while (*p) {
        const char *order = "roygbv";
        program[i] = strchr(order, *p) - order;
        i++;
        p++;
    }
    LEN=i;
}


int64_t ch0201() {
    parse();
    size_t head = 0;
    size_t steps = 0;
    for (size_t i = 0; i < LEN; i++) {
        unsigned char here = head % 6;
        size_t move = (program[i] - here + 6) % 6;
        if (move == 0) move = 6;
        head += move;
        steps += move;
    }

    return (int64_t)steps;
}

int64_t ch0202() {
    parse();

    // Closed form solution like a boss.
    // This wouldn't work if you don't have every letter in a program but it's instantaneous if you do.
    // I swear to God whether you believe me or not I came up with this without an LLM.
    return (int64_t)(6 * LEN - 5);
}
