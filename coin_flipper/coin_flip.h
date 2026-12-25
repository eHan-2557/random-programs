#ifndef COIN_FLIP_H
#define COIN_FLIP_H

// Includes
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <time.h>
#include <stdlib.h>
#include <stdint.h>

// Constants
#define GOLDEN_RATIO_64 0x9e3779b97f4a7c15ULL

// Variables
extern uint8_t no_printing_mode;

// Prototypes
void coin_flip(unsigned long flips);
uint64_t state[4];

// Functions
static inline uint64_t rotl(uint64_t x, uint8_t k){
    return (x << k) | (x >> (64-k));
}

static inline uint64_t split_mix64(uint64_t * x){
    *x += GOLDEN_RATIO_64;
    uint64_t z = 0;
    // Do someting?
    return z;
}
#endif
