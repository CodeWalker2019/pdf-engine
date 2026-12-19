#ifndef PDF_ENGINE_LEXER_HPP
#define PDF_ENGINE_LEXER_HPP
#include <cstddef>
#include <optional>
#include <span>

enum class TokenKind {
    EndOfInput,
    Keyword,
    Number,
    Name,
    DictStart,
    DictEnd,
    ArrayStart,
    ArrayEnd,
    Unknown
};

struct Token {
    TokenKind kind;
    std::span<const unsigned char> lexeme;
};

class Lexer {
    std::span<const unsigned char> input_view;
    std::size_t cursor {0};

    [[nodiscard]] bool is_at_end() const;
    [[nodiscard]] std::optional<unsigned char> peek(std::size_t offset = 0) const;
    [[nodiscard]] std::span<const unsigned char> next_lexeme(std::size_t start_cursor) const;
    std::optional<unsigned char> advance();
    void consume_while_regular();
    void skip_trivia();

    public:
        explicit Lexer(std::span<const unsigned char> view);
        Token next_token();
};

#endif // PDF_ENGINE_LEXER_HPP
