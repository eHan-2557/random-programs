#include "coin_flip.h"

int main(int argc, char ** argv){
    // Parsing the input
    uint64_t flips = 1;
    uint8_t mode = 0;
    for(int i = 1; i < argc; i++){
        if(strcmp(argv[i], "-n") == 0){
            mode |= DO_NOT_PRINT;
            continue;
        }
        else if(strcmp(argv[i], "-u") == 0){
            mode |= URANDOM;
            continue;
        }
        else{
            flips = parse_flips(argv[i]);
            continue;
        }
    }

    // Generating the seed
    uint64_t seed = 0;
    if(mode & URANDOM){
        int fd = open("/dev/urandom", O_RDONLY);
        if (fd < 0) {
            perror("Failed to open /dev/urandom");
            return EXIT_FAILURE;
        }

        ssize_t bytes_read = read(fd, &seed, sizeof(seed));
        if(bytes_read != sizeof(seed)){
            perror("Failed to read enough bytes from urandom");
            close(fd);
            return EXIT_FAILURE;
        }
        close(fd);
    }
    else{
        seed = time(NULL);
        seed = (seed << MEDIUM_ODD) ^ (seed >> (64 - MEDIUM_ODD));
    }
    printf("Seed: %lu\n", seed);

    // Generating the four words
    uint64_t state[4];
    state[0] = split_mix64(&seed);
    state[1] = split_mix64(&seed);
    state[2] = split_mix64(&seed);
    state[3] = split_mix64(&seed);

    // Run the coin flip
    coin_flip(flips, state, mode);
}

void coin_flip(uint64_t flips, uint64_t * state, uint8_t mode){
    printf("コイントスを%lu回する\n", flips);
    uint64_t ura = 0;
    uint64_t omote = 0;
    uint64_t total = 0;
    struct rand_word rw = {
        .word = 0,
        .shifts_left = 0
    };
    uint64_t rand_val = 0;
    uint8_t shifts_left = 0;
    if(mode & DO_NOT_PRINT){
        total = flips;
        while(flips--){
            rand_val = step(state, rand_val, &shifts_left);
            omote += rand_val >> 63;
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
