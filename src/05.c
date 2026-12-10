#include <string.h>

#include "defs.h"

static constexpr unsigned char raw[] = {
    #embed "../data/05.txt" suffix(, )
// #embed "../data/05-test.txt" suffix(, )
    0
};


typedef enum Instruction {
    INS,
    MULT,
    DIV,
    REPLACE,
    OCT,
    BKSP
} Inst;

typedef struct Operation {
    Inst instruction;
    int64_t v1;
    int64_t v2;
} Op;

static Op ops[50] = {0};
static size_t nops = 0;

static void parse() {
    static bool done = false;
    if (done) return;
    done = true;
    char *p = (char *) raw;
    char *end;

    while ((p = strchr(p, '['))) {
        p++;
        Op *op = &ops[nops++];

        switch (*p) {
            case '*': op->instruction = MULT;
                op->v1 = strtoll(p + 1, &end, 10);
                break;
            case '/': op->instruction = DIV;
                op->v1 = strtoll(p + 1, &end, 10);
                break;
            case 'o': op->instruction = OCT;
                break;
            case 'b': op->instruction = BKSP;
                break;
            default: // digit
                op->v1 = strtoll(p, &end, 10);
                if (*end == '-') {
                    op->instruction = REPLACE;
                    op->v2 = strtoll(end + 2, &end, 10);
                } else {
                    op->instruction = INS;
                }
        }
        p = strchr(p, ']');
    }
}

static int64_t apply(int64_t v, const Op *op) {
    switch (op->instruction) {
        case INS:
            if (v == 0)
                return op->v1;
            return v * 10 + op->v1;
        case MULT:
            return v * op->v1;
        case DIV:
            return v / op->v1;
        case REPLACE:
            int64_t r = 0;
            int64_t place = 1;
            do {
                int64_t digit = v % 10;
                if (digit == op->v1) r += op->v2 * place;
                else r += digit * place;
                v /= 10;
                place *= 10;
            } while (v > 0);
            return r;
        case OCT:
            char buf[32];
            snprintf(buf, 32, "%" PRIo64, v);
            char *end;
            return strtoll(buf, &end, 10);
        case BKSP:
            return v / 10;
    }
}

static int64_t capply(const int64_t v, const Op *op) {
    int64_t val = apply(v, op);
    if (val >= 10000) return v;
    return val;
}

static int cmp(const void *a, const void *b) {
    int64_t x = *(const int64_t *)a;
    int64_t y = *(const int64_t *)b;
    return (x > y) - (x < y);
}

int64_t ch0501() {
    parse();
    int64_t vals[1024] = {0};
    size_t h = 0;
    for (size_t i = 0; i < nops; i++) {
        const int64_t v1 = apply(0, &ops[i]);
        vals[h++] = v1;
        for (size_t j = 0; j < nops; j++) {
            const int64_t v2 = apply(v1, &ops[j]);
            vals[h++] = v2;
            for (size_t k = 0; k < nops; k++) {
                vals[h++] = apply(v2, &ops[k]);
            }
        }
    }
    qsort(&vals, h, sizeof (int64_t), cmp);
    int64_t last = -1;
    int64_t answer = 0;
    for (size_t i = 0; i < h; i++) {
        if (vals[i] == last) continue;
        answer += vals[i];
        last = vals[i];
    }
    return answer;
}

static int64_t stack[10000];
static size_t top = 0;
static void push(const int64_t value) {
    stack[top] = value;
    top++;
}
static int64_t pop() {
    return stack[--top];
}

int64_t ch0502() {
    parse();
    push(0);
    bool seen[10000] = {false};
    do {
        const int64_t val = pop();
        for (size_t i = 0; i < nops; i++) {
            const int64_t res = capply(val, &ops[i]);
            if (seen[res]) continue;
            push(res);
            seen[res] = true;
        }
    } while (top > 0);
    int64_t sum = 0;
    for (size_t i = 0; i < 10000; i++) sum += seen[i] ? (int64_t)i : 0;
    return sum;
}
