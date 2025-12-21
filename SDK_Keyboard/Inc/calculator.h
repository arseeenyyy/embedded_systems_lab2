#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <stdint.h>

typedef enum {
    FIRST,
    FUNCTION,
    SECOND
} Mode;

typedef enum {
    ZERO = 0,
    ONE,
    TWO,
    THREE,
    FOUR,
    FIVE,
    SIX,
    SEVEN,
    EIGHT,
    NINE,
    EQ,
    FUN,
    NOT_PRESSED
} Key;

typedef enum {
    PLUS = 0,
    MINUS,
    MUL,
    DIV,
    MOD
} Operation;

void run(void);

#endif
