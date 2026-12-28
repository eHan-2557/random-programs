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

// Constants
#define GOLDEN_RATIO_64 0x9e3779b97f4a7c15ULL
#define SMALL_SHIFT_CONSTANT 27
#define LARGE_SHIFT_CONSTANT 30
#define SMALL_ODD 17
#define MEDIUM_ODD 25
#define DO_NOT_PRINT 0b00000001
#define URANDOM 0b00000010

// Structs
struct coin_flip_meta {
    uint64_t flips;
    uint8_t mode;
};

struct rand_word {
    uint64_t word;
    uint8_t shifts_left;
    uint64_t state[4];
};

// Prototypes
void coin_flip(struct coin_flip_meta meta, struct rand_word rw);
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

static inline void step_sf(struct rand_word * rw){
    if(rw->shifts_left){
        rw->shifts_left--;
        rw->word <<= 1;
    }
    else{
        uint64_t t = rotl(rw->state[0] + rw->state[3], 23) + rw->state[0];

        // Random shifts
        uint64_t shift_temp = rw->state[1] << SMALL_ODD;
        rw->state[2] ^= rw->state[0];
        rw->state[3] ^= rw->state[1];
        rw->state[1] ^= rw->state[2];
        rw->state[0] ^= rw->state[3];
        rw->state[2] ^= shift_temp;
        rw->state[3] = rotl(rw->state[3], 45);
        rw->shifts_left = 63;
        rw->word = t;
    }
}

static inline void step_simple(struct rand_word * rw){
    uint64_t t = rotl(rw->state[0] + rw->state[3], 23) + rw->state[0];

    // Random shifts
    uint64_t shift_temp = rw->state[1] << SMALL_ODD;
    rw->state[2] ^= rw->state[0];
    rw->state[3] ^= rw->state[1];
    rw->state[1] ^= rw->state[2];
    rw->state[0] ^= rw->state[3];
    rw->state[2] ^= shift_temp;
    rw->state[3] = rotl(rw->state[3], 45);
    rw->word = t;
}

#endif
