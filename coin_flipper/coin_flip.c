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

// Variables
extern uint8_t no_printing_mode;

// Prototypes
void coin_flip(unsigned long flips);
unsigned long parse_flips(const char *arg);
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

unsigned long parse_flips(const char *arg){
    if(arg == NULL || *arg == '\0' || *arg == '-'){
        fprintf(stderr, "Error: Please enter a positive number of flips.\n");
        exit(EXIT_FAILURE);
    }
    char *endptr;
    errno = 0;
    unsigned long val = strtoul(arg, &endptr, 10);
    if(errno == ERANGE || *endptr != '\0'){
        fprintf(stderr, "Error: Invalid or out-of-range number '%s'.\n", arg);
        exit(EXIT_FAILURE);
    }
    return val;
}

// Variable declarations
uint8_t no_printing_mode = 0;

int main(int argc, char ** argv){
    srand(time(NULL));
    if(argc > 2 && strcmp(argv[1], "-n") == 0){
        no_printing_mode = no_printing_mode | 1;
        coin_flip(parse_flips(argv[2]));
    }
    else if(argc > 1) coin_flip(parse_flips(argv[1]));
    else coin_flip(1);
}

void coin_flip(unsigned long flips){
    printf("コイントスを%lu回する\n", flips);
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
    printf("表: %lu; 裏: %lu\n", omote, ura);
    unsigned long total = omote+ura;
    if(total > 0){
        long double omote_pct = ((long double)omote / total) * 100.0L;
        long double ura_pct = ((long double)ura / total) * 100.0L;
        printf("表は%.4Lf%%で、裏は%.4Lf%%です\n", omote_pct, ura_pct);
    }
}
