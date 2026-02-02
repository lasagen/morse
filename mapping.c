#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* letters[26] = {".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....",
    "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.",
    "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--.."};

char* digits[10] = {"-----", ".----", "..---", "...--", "....-", ".....",
    "-....", "--...", "---..", "----."};

char* words_to_morse(char* message) {
    int index, i;
    char c;
    int offset = 0; // for result buffer
    char* result = malloc(6 * strlen(message)); // max morse chars + space

    for (i = 0; i < strlen(message); i++) {
        c = message[i];
        switch(c) {
            case 'a' ... 'z':
                index = c - 'a';
                offset += sprintf(result + offset, "%s ", letters[index]);
                break;
            case '0' ... '9':
                index = c - '0';
                offset += sprintf(result + offset, "%s ", digits[index]);
                break;
            default:
                printf("Invalid character %c\n", c);
                exit(1);
        }
    }
    return result;
}