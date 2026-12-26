#ifndef COIN_FLIP_H
#define COIN_FLIP_H

// Includes
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <time.h>
#include <stdlib.h>
#include <stdint.h>
#include <errno.h>

// Constants
#define GOLDEN_RATIO_64 0x9e3779b97f4a7c15ULL
#define SMALL_SHIFT_CONSTANT 6
#define LARGE_SHIFT_CONSTANT 32
#define SMALL_ODD 17
#define MEDIUM_ODD 25

// Variables
extern uint8_t no_printing_mode;
extern uint64_t state[4];

// Prototypes
void coin_flip(unsigned long flips);
unsigned long parse_flips(const char *arg);

// Functions
static inline uint64_t rotl(uint64_t x, uint8_t k){
    return (x << k) | (x >> (64-k));
}

static inline uint64_t split_mix64(uint64_t * x){
    *x += GOLDEN_RATIO_64;
    uint64_t z = *x;
    z ^= z >> SMALL_SHIFT_CONSTANT;
    z *= SMALL_ODD;
    z ^= z >> LARGE_SHIFT_CONSTANT;
    z *= MEDIUM_ODD;
    z ^= z >> LARGE_SHIFT_CONSTANT;
    return z;
}

static inline uint64_t step(uint64_t * s){
    uint64_t t = rotl(s[0] + s[3], 23) + s[0];

    // Random shifts
    uint64_t shift_temp = s[1] << SMALL_ODD;
    s[2] ^= s[0];
    s[3] ^= s[1];
    s[1] ^= s[2];
    s[0] ^= s[3];
    s[2] ^= shift_temp;
    s[3] = rotl(s[3], 45);
    return t;
}

#endif
