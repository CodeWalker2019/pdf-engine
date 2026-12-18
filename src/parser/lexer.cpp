#include "lexer.hpp"
#include <algorithm>
#include <cstddef>
#include "helpers/lexer.hpp"

Lexer::Lexer(std::span<const unsigned char> view): input_view(view) {}

void Lexer::skip_trivia() {
    while (!is_at_end()) {
        const auto c = peek();

        if (is_whitespace(*c)) {
            advance();
            continue;
        }
        
        if (is_comment(*c)) {
            advance();
            while (!is_at_end() && !is_newline(*peek())) advance();
            continue;
        }

        break;
    }
}

bool Lexer::is_at_end() const {
    return cursor >= input_view.size();
}

std::optional<unsigned char> Lexer::advance() {
    if (!is_at_end()) return input_view[cursor++];
    return std::nullopt;
}

std::optional<unsigned char> Lexer::peek(std::size_t offset) const {
    if (is_at_end() || offset >= input_view.size() - cursor) {
        return std::nullopt;
    }
    
    const std::size_t peek_cursor = cursor + offset;
    return input_view[peek_cursor];
}

std::span<const unsigned char> Lexer::next_lexeme(std::size_t start_cursor) const {
    return input_view.subspan(start_cursor, cursor - start_cursor);
}

void Lexer::consume_while_regular() {
    while (
        !is_at_end()
        && !is_whitespace(*peek())
        && !is_delimiter(*peek())) {
        advance();
    }
}

Token Lexer::next_token() {
    skip_trivia();

    if (is_at_end()) return { .kind = TokenKind::EndOfInput, .lexeme = {} };

    const std::size_t start_cursor = cursor;
    const auto c = advance();
    
    if (!c) return { .kind = TokenKind::EndOfInput, .lexeme = {} };
    
    switch (*c) {
        case '[':
            return { .kind = TokenKind::ArrayStart, .lexeme = next_lexeme(start_cursor) };
        case ']':
            return { .kind = TokenKind::ArrayEnd, .lexeme = next_lexeme(start_cursor) };
        case '>':
            if (peek() != '>') return { .kind = TokenKind::Unknown, .lexeme = next_lexeme(start_cursor) };
            advance();
            return { .kind = TokenKind::DictEnd, .lexeme = next_lexeme(start_cursor) };
        case '<':
            if (peek() != '<') return { .kind = TokenKind::Unknown, .lexeme = next_lexeme(start_cursor) };
            advance();
            return { .kind = TokenKind::DictStart, .lexeme = next_lexeme(start_cursor) };
        case '/':
            consume_while_regular();
            return { .kind = TokenKind::Name, .lexeme = next_lexeme(start_cursor) };
        default:
            consume_while_regular();
            const auto lexeme = next_lexeme(start_cursor);
            if (std::ranges::all_of(lexeme, is_number)) {
                return { .kind = TokenKind::Number, .lexeme = lexeme };
            }
            return { .kind = TokenKind::Keyword, .lexeme = next_lexeme(start_cursor) };
    }
}
