#include "coin_flip.h"

// Variable declarations
uint8_t no_printing_mode = 0;
uint64_t state[4];

int main(int argc, char ** argv){
    uint64_t seed = time(NULL);
    state[0] = split_mix64(&seed);
    state[1] = split_mix64(&seed);
    state[2] = split_mix64(&seed);
    state[3] = split_mix64(&seed);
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
            uint64_t next_val = step(state);
            if((next_val >> 63) & 1){
                    omote++;
            }
            else{
                ura++;
            }
        }
    }
    else{
        while(flips--){
            uint64_t next_val = step(state);
            if((next_val >> 63) & 1){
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
