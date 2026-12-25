#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <time.h>
#include <stdlib.h>
#include <stdint.h>

#define GOLDEN_RATIO_64 0x9e3779b97f4a7c15ULL;
uint8_t no_printing_mode = 0;
void coin_flip(unsigned long flips);
uint64_t state[4];

static inline uint64_t rotl(uint64_t x, uint8_t k){
    return (x << k) | (x >> (64-k));
}

static inline uint64_t split_mix64(uint64_t * x){
    *x += GOLDEN_RATIO_64;
    return z;
}

int main(int argc, char ** argv){
    srand(time(NULL));
    if(argc > 2 && strcmp(argv[1], "-n") == 0){
        no_printing_mode = no_printing_mode | 1;
        coin_flip(atol(argv[2]));
    }
    else if(argc > 1) coin_flip(atol(argv[1]));
    else coin_flip(1);
}

void coin_flip(unsigned long flips){
    printf("コイントスを%ld回する\n", flips);
    unsigned long ura = 0;
    unsigned long omote = 0;
    if(no_printing_mode & 1){
        while(flips--){
            if(rand() & 1){
                    omote++;
            }
            else{
                ura++;
            }
        }
    }
    else{
        while(flips--){
            if(rand() & 1){
                    printf("表が出た\n");
                    omote++;
            }
            else{
                printf("裏が出た\n");
                ura++;
            }
        }
    }
    printf("表: %ld; 裏: %ld\n", omote, ura);
    unsigned long total = omote+ura;
    long double omote_pct = ((double)omote / total) * 100.0;
    long double ura_pct = ((double)ura / total) * 100.0;
    printf("表は%.4Lf%%で、裏は%.4Lf%%です\n", omote_pct, ura_pct);
}
