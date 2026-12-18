#ifndef LEXER_HELPERS_HPP
#define LEXER_HELPERS_HPP

bool is_whitespace(const unsigned char c);
bool is_newline(const unsigned char c);
bool is_comment(const unsigned char c);
bool is_delimiter(const unsigned char c);
bool is_number(const unsigned char c);

#endif // LEXER_HELPERS_HPP