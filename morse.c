#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "mapping.h"

#define SAMPLE_RATE 4000 // in hz, affects tone
#define SAMPLES_LONG 2000 // unfortunately, in samples for now, not time units
#define SAMPLES_SHORT 300

#define LETTERS_GAP 400 // in milliseconds
#define WORDS_GAP 700 // in milliseconds

void play_long() {
    char* cmd;
    asprintf(&cmd, "aplay /dev/random -r %d -s %d;", SAMPLE_RATE, SAMPLES_LONG);
    system(cmd);
    free(cmd);
}

void play_short() {
    char* cmd;
    asprintf(&cmd, "aplay /dev/random -r %d -s %d;", SAMPLE_RATE, SAMPLES_SHORT);
    system(cmd);
    free(cmd);
}

void sleep_ms(int ms) {
    usleep(ms * 1000);
}

int main(int argc, char* argv[]) {
    char* message;
    char c;
    int i, j;

    if (argc < 2) {
        printf("Usage: ./morse [message] ...\n");
        printf("Example: ./morse i am the walrus\n");
        exit(1);
    }

    for (j = 1; j < argc; j++) {
        message = words_to_morse(argv[j]);
        printf("%s\n", message);
        for (i = 0; i < strlen(message); i++) {
            c = message[i];
            switch(c) {
                case '-':
                    play_long();
                    break;
                case '.':
                    play_short();
                    break;
                case ' ':
                    sleep_ms(LETTERS_GAP);
                    break;
                default:
                    printf("Invalid character %c\n", c);
                    exit(1);
            }
        }
        sleep_ms(WORDS_GAP);
    }
    
    free(message);
    exit(0);
}