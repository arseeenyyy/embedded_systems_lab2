#include "calculator.h"
#include "oled.h"
#include "kb.h"

void show_error(void) {
    oled_Reset();
    oled_SetCursor(40, 20);
    oled_WriteString("ERR", Font_11x18, White);
    oled_UpdateScreen();
    HAL_Delay(1000);
}

void write_number(int64_t number) {
    char chars[18] = {0};
    uint16_t idx = 0;
    uint16_t is_minus = 0;

    if (number < 0) {
        is_minus = 1;
        number = -number;
    }

    while (number > 0) {
        chars[idx] = (number % 10) + '0';
        number /= 10;
        idx++;
    }

    if (idx == 0) {
        idx = 1;
        chars[0] = '0';
    }

    if (is_minus) {
        chars[idx] = '-';
        idx++;
    }

    while (idx > 0) {
        idx--;
        oled_WriteChar(chars[idx], Font_7x10, White);
    }
}

Key get_pressed_key(void) {
    uint8_t rows[4] = {ROW4, ROW3, ROW2, ROW1};

    for (int i = 0; i < 4; i++) {
        uint8_t col = Check_Row(rows[i]);

        if (col == 0x00) continue;

        switch (i) {
            case 0:
                if (col == 0x01) return FUN;
                if (col == 0x02) return EQ;
                if (col == 0x04) return ZERO;
                break;
            case 1:
                if (col == 0x01) return THREE;
                if (col == 0x02) return TWO;
                if (col == 0x04) return ONE;
                break;
            case 2:
                if (col == 0x01) return SIX;
                if (col == 0x02) return FIVE;
                if (col == 0x04) return FOUR;
                break;
            case 3:
                if (col == 0x01) return NINE;
                if (col == 0x02) return EIGHT;
                if (col == 0x04) return SEVEN;
                break;
        }
    }

    return NOT_PRESSED;
}

void do_unary_op(Operation op, int64_t *a) {
    switch (op) {
        case PLUS: break;
        case MINUS: *a = -(*a); break;
        case MUL: *a = (*a) * (*a); break;
        case DIV: *a = (*a != 0) ? 1 : 0; break;
        case MOD: *a = 0; break;
    }
}

void do_binary_op(Operation op, int64_t *a, int64_t b) {
    switch (op) {
        case PLUS: *a += b; break;
        case MINUS: *a -= b; break;
        case MUL: *a *= b; break;
        case DIV: *a = *a / b; break;
        case MOD: *a = *a % b; break;
    }
}

void show_op(Operation op) {
    oled_SetCursor(0, 10);
    switch (op) {
        case PLUS: oled_WriteChar('+', Font_7x10, White); break;
        case MINUS: oled_WriteChar('-', Font_7x10, White); break;
        case MUL: oled_WriteChar('*', Font_7x10, White); break;
        case DIV: oled_WriteChar('/', Font_7x10, White); break;
        case MOD: oled_WriteChar('%', Font_7x10, White); break;
    }
}

void handle_first(Key key, int64_t *a, uint8_t *lenA, Operation *op, Mode *mode) {
    if (*lenA == 0) oled_Reset();

    switch (key) {
        case EQ: break;
        case FUN:
            if (*lenA == 0) {
                oled_SetCursor(0, 0);
                oled_WriteChar('0', Font_7x10, White);
            }
            *op = PLUS;
            *mode = FUNCTION;
            oled_SetCursor(0, 10);
            oled_WriteChar('+', Font_7x10, White);
            break;
        default:
            (*lenA)++;
            *a = (*a * 10) + key;
            oled_WriteChar(key + '0', Font_7x10, White);
            break;
    }
}

void handle_func(Key key, int64_t *a, int64_t *b, uint8_t *lenB, Operation *op, Mode *mode) {
    switch (key) {
        case EQ:
            do_unary_op(*op, a);
            oled_Reset();
            write_number(*a);
            *op = PLUS;
            *mode = FUNCTION;
            oled_SetCursor(0, 10);
            oled_WriteChar('+', Font_7x10, White);
            break;
        case FUN:
            *op = (*op + 1) % 5;
            show_op(*op);
            break;
        default:
            *lenB = 1;
            *b = key;
            *mode = SECOND;
            oled_SetCursor(0, 20);
            oled_WriteChar(key + '0', Font_7x10, White);
            break;
    }
}

void handle_second(Key key, int64_t *a, int64_t *b, uint8_t *lenA, uint8_t *lenB,
                   Operation *op, Mode *mode) {
    if (key == EQ || key == FUN) {
        if ((*op == DIV || *op == MOD) && *b == 0) {
            show_error();
            *a = 0; *b = 0; *lenA = 0; *lenB = 0; *op = PLUS; *mode = FIRST;
            return;
        }

        do_binary_op(*op, a, *b);
        oled_Reset();
        write_number(*a);
        *op = PLUS;
        *mode = FUNCTION;
        oled_SetCursor(0, 10);
        oled_WriteChar('+', Font_7x10, White);
        *b = 0;
        *lenB = 0;
    } else {
        (*lenB)++;
        *b = (*b * 10) + key;
        oled_WriteChar(key + '0', Font_7x10, White);
    }
}

void run(void) {
    oled_Reset();
    oled_WriteString("Rubtsov&Petrov MK2", Font_7x10, White);
    oled_UpdateScreen();
    HAL_Delay(2000);

    int64_t a = 0, b = 0;
    uint8_t lenA = 0, lenB = 0;
    Mode mode = FIRST;
    Operation operation = PLUS;
    Key newKey = NOT_PRESSED;

    while (1) {
        newKey = get_pressed_key();

        if (newKey != NOT_PRESSED) {
            switch (mode) {
                case FIRST:
                    handle_first(newKey, &a, &lenA, &operation, &mode);
                    break;
                case FUNCTION:
                    handle_func(newKey, &a, &b, &lenB, &operation, &mode);
                    break;
                case SECOND:
                    handle_second(newKey, &a, &b, &lenA, &lenB, &operation, &mode);
                    break;
            }
            oled_UpdateScreen();
        }

        newKey = NOT_PRESSED;
        HAL_Delay(50);
    }
}
