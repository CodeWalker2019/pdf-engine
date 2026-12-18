#include "lexer.hpp"

bool is_newline(const unsigned char c) {
    return c == '\n' || c == '\r';
}

bool is_whitespace(const unsigned char c) {
    switch (c) {
        case '\0':
        case '\t':
        case '\n':
        case '\f':
        case '\r':
        case ' ':
            return true;
        default:
            return false;
    }
}

bool is_delimiter(const unsigned char c) {
    switch (c) {
        case '(':
        case ')':
        case '<':
        case '>':
        case '[':
        case ']':
        case '{':
        case '}':
        case '/':
        case '%':
            return true;
        default:
            return false;
    }
}

bool is_number(const unsigned char c) {
    return c >= '0' && c <= '9';
}

bool is_comment(const unsigned char c) {
    return c == '%';
}
