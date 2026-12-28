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
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

// Constants
#define GOLDEN_RATIO_64 0x9e3779b97f4a7c15ULL
#define SMALL_SHIFT_CONSTANT 6
#define LARGE_SHIFT_CONSTANT 32
#define SMALL_ODD 17
#define MEDIUM_ODD 25
#define DO_NOT_PRINT 0b00000001
#define URANDOM 0b00000010

// Structs
struct coin_flip_meta {
    uint64_t flips;
    uint64_t state[4];
    uint8_t mode;
};

struct rand_word {
    uint64_t word;
    uint8_t shifts_left;
};

// Prototypes
void coin_flip(uint64_t flips, uint64_t * state, uint8_t mode);
uint64_t parse_flips(const char *arg);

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

static inline uint64_t step(uint64_t * state, uint64_t rand_val, uint8_t * shifts_left){
    if(*shifts_left){
        (*shifts_left)--;
        return rand_val <<= 1;
    }
    else{
        uint64_t t = rotl(state[0] + state[3], 23) + state[0];

        // Random shifts
        uint64_t shift_temp = state[1] << SMALL_ODD;
        state[2] ^= state[0];
        state[3] ^= state[1];
        state[1] ^= state[2];
        state[0] ^= state[3];
        state[2] ^= shift_temp;
        state[3] = rotl(state[3], 45);
        (*shifts_left) = 63;
        return t;
    }
}

#endif
