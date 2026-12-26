#include "coin_flip.h"

int main(int argc, char ** argv){
    uint64_t state[4];
    uint64_t seed = time(NULL);
    state[0] = split_mix64(&seed);
    state[1] = split_mix64(&seed);
    state[2] = split_mix64(&seed);
    state[3] = split_mix64(&seed);

    // parsingn the input and doing the action
    if(argc > 2 && strcmp(argv[1], "-n") == 0){
        coin_flip(parse_flips(argv[2]), state, DO_NOT_PRINT);
    }
    else if(argc > 1) coin_flip(parse_flips(argv[1]), state, 0);
    else coin_flip(1, state, 0);
}

void coin_flip(uint64_t flips, uint64_t * state, uint8_t mode){
    printf("コイントスを%lu回する\n", flips);
    uint64_t ura = 0;
    uint64_t omote = 0;
    uint64_t total = 0;
    uint64_t rand_val = 0;
    uint8_t shifts_left = 0;
    if(mode & DO_NOT_PRINT){
        while(flips--){
            rand_val = step(state, rand_val, &shifts_left);
            if((rand_val >> 63) & 1){
                    omote++;
            }
            total++;
        }
        ura = total - omote;
    }
    else{
        while(flips--){
            rand_val = step(state, rand_val, &shifts_left);
            if((rand_val >> 63) & 1){
                    printf("表が出た\n");
                    omote++;
            }
            else{
                printf("裏が出た\n");
                ura++;
            }
        }
        total = omote+ura;
    }
    printf("表: %lu; 裏: %lu\n", omote, ura);
    if(total > 0){
        long double omote_pct = ((long double)omote / total) * 100.0L;
        long double ura_pct = ((long double)ura / total) * 100.0L;
        printf("表は%.4Lf%%で、裏は%.4Lf%%です\n", omote_pct, ura_pct);
    }
}

uint64_t parse_flips(const char *arg){
    if(arg == NULL || *arg == '\0' || *arg == '-'){
        fprintf(stderr, "Error: Please enter a positive number of flips.\n");
        exit(EXIT_FAILURE);
    }
    char *endptr;
    errno = 0;
    uint64_t val = strtoul(arg, &endptr, 10);
    if(errno == ERANGE || *endptr != '\0'){
        fprintf(stderr, "Error: Invalid or out-of-range number '%s'.\n", arg);
        exit(EXIT_FAILURE);
    }
    return val;
}
