#include "register_svc/json.hpp"

#include <cctype>

namespace json {

namespace {

class Parser {
public:
    explicit Parser(const std::string& s) : s_(s) {}

    Value document() {
        Value v = value();
        skip_ws();
        if (i_ != s_.size()) fail("Extra data");
        return v;
    }

private:
    const std::string& s_;
    std::size_t i_ = 0;

    [[noreturn]] void fail(const std::string& msg) const {
        throw ParseError(msg + " at position " + std::to_string(i_));
    }

    void skip_ws() {
        while (i_ < s_.size() && (s_[i_] == ' ' || s_[i_] == '\t' || s_[i_] == '\n' || s_[i_] == '\r')) ++i_;
    }

    char peek() {
        skip_ws();
        if (i_ >= s_.size()) fail("Unexpected end of input");
        return s_[i_];
    }

    void expect(char c) {
        if (peek() != c) fail(std::string("Expected '") + c + "'");
        ++i_;
    }

    Value value() {
        switch (peek()) {
            case '{': return object();
            case '[': return array();
            case '"': {
                Value v;
                v.type = Value::Type::String;
                v.str = string();
                return v;
            }
            case 't': return literal("true", Value::Type::Bool);
            case 'f': return literal("false", Value::Type::Bool);
            case 'n': return literal("null", Value::Type::Null);
            default: return number();
        }
    }

    Value literal(const std::string& word, Value::Type type) {
        if (s_.compare(i_, word.size(), word) != 0) fail("Invalid literal");
        i_ += word.size();
        Value v;
        v.type = type;
        return v;
    }

    std::size_t digits() {
        std::size_t start = i_;
        while (i_ < s_.size() && std::isdigit(static_cast<unsigned char>(s_[i_]))) ++i_;
        return i_ - start;
    }

    Value number() {
        if (s_[i_] == '-') ++i_;
        if (digits() == 0) fail("Invalid value");
        if (i_ < s_.size() && s_[i_] == '.') {
            ++i_;
            if (digits() == 0) fail("Invalid fraction");
        }
        if (i_ < s_.size() && (s_[i_] == 'e' || s_[i_] == 'E')) {
            ++i_;
            if (i_ < s_.size() && (s_[i_] == '+' || s_[i_] == '-')) ++i_;
            if (digits() == 0) fail("Invalid exponent");
        }
        Value v;
        v.type = Value::Type::Number;
        return v;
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

    unsigned hex4() {
        if (i_ + 4 > s_.size()) fail("Truncated \\u escape");
        unsigned cp = 0;
        for (int k = 0; k < 4; ++k) {
            char c = s_[i_++];
            if (!std::isxdigit(static_cast<unsigned char>(c))) fail("Invalid \\u escape");
            cp = cp * 16 + static_cast<unsigned>(std::isdigit(static_cast<unsigned char>(c)) ? c - '0'
                                                  : std::tolower(static_cast<unsigned char>(c)) - 'a' + 10);
        }
        return cp;
    }

    std::string string() {
        expect('"');
        std::string out;
        for (;;) {
            if (i_ >= s_.size()) fail("Unterminated string");
            char c = s_[i_++];
            if (c == '"') return out;
            if (static_cast<unsigned char>(c) < 0x20) fail("Control character in string");
            if (c != '\\') {
                out += c;
                continue;
            }
            if (i_ >= s_.size()) fail("Unterminated string");
            char e = s_[i_++];
            switch (e) {
                case '"': out += '"'; break;
                case '\\': out += '\\'; break;
                case '/': out += '/'; break;
                case 'b': out += '\b'; break;
                case 'f': out += '\f'; break;
                case 'n': out += '\n'; break;
                case 'r': out += '\r'; break;
                case 't': out += '\t'; break;
                case 'u': append_utf8(out, hex4()); break;
                default: fail("Invalid escape");
            }
        }
    }

    Value array() {
        Value v;
        v.type = Value::Type::Array;
        expect('[');
        if (peek() == ']') {
            ++i_;
            return v;
        }
        for (;;) {
            v.arr.push_back(value());
            if (peek() == ',') {
                ++i_;
                continue;
            }
            expect(']');
            return v;
        }
    }

    Value object() {
        Value v;
        v.type = Value::Type::Object;
        expect('{');
        if (peek() == '}') {
            ++i_;
            return v;
        }
        for (;;) {
            std::string key = string();
            expect(':');
            v.obj[key] = value();
            if (peek() == ',') {
                ++i_;
                continue;
            }
            expect('}');
            return v;
        }
    }
};

}  // namespace

Value parse(const std::string& text) { return Parser(text).document(); }

}  // namespace json
