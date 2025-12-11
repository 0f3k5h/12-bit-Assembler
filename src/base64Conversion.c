/*
base64Conversion.c:
Dealing with the conversion from the binary word to the base64 format.
*/

#include "base64Conversion.h"

/*Macros*/
#define FIRST_BIT 0
#define MIDDLE_BIT 6
#define LAST_BIT 12
#define BASE_64_LINE_SIZE 3

/*Convert decimal in the range 0-63 to its base64 equivalent*/
static char decimal_to_base64(int value) {
    char base64_chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    return base64_chars[value];
}

/*Convert word of 12 bits to two base64 characters*/
char *convert_to_base64(const char *bitArray) {
    static char base64_str[BASE_64_LINE_SIZE];
    int i;
    int last_six_bits;

    /*Convert first 6 bits to Base64*/
    int first_six_bits = FIRST_BIT;
    for (i = FIRST_BIT; i < MIDDLE_BIT; i++) {
        first_six_bits <<= 1;
        first_six_bits |= (bitArray[i] == '1') ? 1 : 0;
    }
    /*Insert the first base64 char to the return array*/
    base64_str[0] = decimal_to_base64(first_six_bits);

    /*Convert last 6 bits to Base64*/
    last_six_bits = FIRST_BIT;
    for (i = MIDDLE_BIT; i < LAST_BIT; i++) {
        last_six_bits <<= 1;
        last_six_bits |= (bitArray[i] == '1') ? 1 : 0;
    }
    /*Insert the second base64 char to the return array*/
    base64_str[1] = decimal_to_base64(last_six_bits);

    return base64_str;
}

