#include "json.hpp"

#include <cctype>
#include <stdexcept>

namespace json {
namespace {

class Parser {
public:
    explicit Parser(const std::string& t) : text_(t) {}

    Value parse_document() {
        Value v = parse_value();
        skip_ws();
        if (pos_ != text_.size()) fail("Extra data");
        return v;
    }

private:
    const std::string& text_;
    size_t pos_ = 0;

    [[noreturn]] void fail(const std::string& what) const {
        throw std::runtime_error(what + " at position " + std::to_string(pos_));
    }

    void skip_ws() {
        while (pos_ < text_.size() && std::isspace(static_cast<unsigned char>(text_[pos_]))) ++pos_;
    }

    char peek() {
        skip_ws();
        if (pos_ >= text_.size()) fail("Unexpected end of input");
        return text_[pos_];
    }

    void expect(char c) {
        if (peek() != c) fail(std::string("Expected '") + c + "'");
        ++pos_;
    }

    void literal(const std::string& word) {
        if (text_.compare(pos_, word.size(), word) != 0) fail("Invalid literal");
        pos_ += word.size();
    }

    Value parse_value() {
        char c = peek();
        Value v;
        if (c == '{') return parse_object();
        if (c == '[') return parse_array();
        if (c == '"') {
            v.type = Value::Type::String;
            v.str = parse_string();
        } else if (c == 't' || c == 'f') {
            v.type = Value::Type::Bool;
            v.boolean = (c == 't');
            literal(v.boolean ? "true" : "false");
        } else if (c == 'n') {
            literal("null");
        } else {
            v = parse_number();
        }
        return v;
    }

    Value parse_number() {
        size_t start = pos_;
        while (pos_ < text_.size() &&
               (std::isdigit(static_cast<unsigned char>(text_[pos_])) || std::string("+-.eE").find(text_[pos_]) != std::string::npos))
            ++pos_;
        if (start == pos_) fail("Unexpected character");
        Value v;
        v.type = Value::Type::Number;
        v.str = text_.substr(start, pos_ - start);
        return v;
    }

    Value parse_array() {
        Value v;
        v.type = Value::Type::Array;
        expect('[');
        if (peek() == ']') {
            ++pos_;
            return v;
        }
        for (;;) {
            v.array.push_back(parse_value());
            if (peek() == ',') {
                ++pos_;
                continue;
            }
            expect(']');
            return v;
        }
    }

    Value parse_object() {
        Value v;
        v.type = Value::Type::Object;
        expect('{');
        if (peek() == '}') {
            ++pos_;
            return v;
        }
        for (;;) {
            if (peek() != '"') fail("Expected string key");
            std::string key = parse_string();
            expect(':');
            v.object[key] = parse_value();
            if (peek() == ',') {
                ++pos_;
                continue;
            }
            expect('}');
            return v;
        }
    }

    unsigned parse_hex4() {
        if (pos_ + 4 > text_.size()) fail("Truncated \\u escape");
        unsigned code = 0;
        for (int i = 0; i < 4; ++i) {
            char h = text_[pos_++];
            code <<= 4;
            if (h >= '0' && h <= '9') code |= static_cast<unsigned>(h - '0');
            else if (h >= 'a' && h <= 'f') code |= static_cast<unsigned>(h - 'a' + 10);
            else if (h >= 'A' && h <= 'F') code |= static_cast<unsigned>(h - 'A' + 10);
            else fail("Invalid \\u escape");
        }
        return code;
    }

    static void append_utf8(std::string& out, unsigned cp) {
        if (cp < 0x80) {
            out += static_cast<char>(cp);
        } else if (cp < 0x800) {
            out += static_cast<char>(0xC0 | (cp >> 6));
            out += static_cast<char>(0x80 | (cp & 0x3F));
        } else {
            out += static_cast<char>(0xE0 | (cp >> 12));
            out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
            out += static_cast<char>(0x80 | (cp & 0x3F));
        }
    }

    std::string parse_string() {
        expect('"');
        std::string out;
        for (;;) {
            if (pos_ >= text_.size()) fail("Unterminated string");
            char c = text_[pos_++];
            if (c == '"') return out;
            if (c != '\\') {
                out += c;
                continue;
            }
            if (pos_ >= text_.size()) fail("Unterminated string");
            char e = text_[pos_++];
            switch (e) {
                case '"': out += '"'; break;
                case '\\': out += '\\'; break;
                case '/': out += '/'; break;
                case 'b': out += '\b'; break;
                case 'f': out += '\f'; break;
                case 'n': out += '\n'; break;
                case 'r': out += '\r'; break;
                case 't': out += '\t'; break;
                case 'u': append_utf8(out, parse_hex4()); break;
                default: fail("Invalid escape");
            }
        }
    }
};

}  // namespace

Value parse(const std::string& text) { return Parser(text).parse_document(); }

}  // namespace json
