#ifndef Calculator
#define Calculator

enum Mode {
    FIRST,
    FUNCTION,
    SECOND
};

enum Key {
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
};

enum Operation {
    PLUS = 0,
    MINUS,
    MUL,
    DIV,
    MOD
};

void run(void);

#endif
