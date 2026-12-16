#include "json.hpp"

#include <cctype>
#include <cstddef>
#include <stdexcept>

namespace svc {
namespace {

class Parser {
public:
    explicit Parser(const std::string& s) : s_(s) {}

    JsonValue parse() {
        JsonValue v = value();
        ws();
        if (i_ != s_.size()) fail("trailing characters");
        return v;
    }

private:
    const std::string& s_;
    std::size_t i_ = 0;

    [[noreturn]] static void fail(const char* msg) {
        throw std::invalid_argument(std::string("Invalid JSON: ") + msg);
    }

    void ws() {
        while (i_ < s_.size() && std::isspace(static_cast<unsigned char>(s_[i_]))) ++i_;
    }

    void expect(char c) {
        ws();
        if (i_ >= s_.size() || s_[i_] != c) fail("unexpected token");
        ++i_;
    }

    bool peek(char c) {
        ws();
        return i_ < s_.size() && s_[i_] == c;
    }

    void literal(const char* word) {
        for (const char* p = word; *p; ++p) {
            if (i_ >= s_.size() || s_[i_] != *p) fail("bad literal");
            ++i_;
        }
    }

    JsonValue value() {
        ws();
        if (i_ >= s_.size()) fail("unexpected end");
        JsonValue v;
        char c = s_[i_];
        if (c == '{') {
            v.kind = JsonValue::Kind::Object;
            object(v);
        } else if (c == '[') {
            v.kind = JsonValue::Kind::Array;
            array();
        } else if (c == '"') {
            v.kind = JsonValue::Kind::String;
            v.str = string();
        } else if (c == 't') {
            v.kind = JsonValue::Kind::Bool;
            literal("true");
        } else if (c == 'f') {
            v.kind = JsonValue::Kind::Bool;
            literal("false");
        } else if (c == 'n') {
            literal("null");
        } else {
            v.kind = JsonValue::Kind::Number;
            number();
        }
        return v;
    }

    void number() {
        std::size_t start = i_;
        while (i_ < s_.size() && std::string("+-0123456789.eE").find(s_[i_]) != std::string::npos) ++i_;
        if (i_ == start) fail("unexpected token");
    }

    void object(JsonValue& v) {
        expect('{');
        if (peek('}')) {
            ++i_;
            return;
        }
        do {
            ws();
            if (!peek('"')) fail("object key must be a string");
            std::string key = string();
            expect(':');
            v.obj[key] = value();
        } while (more('}'));
    }

    void array() {
        expect('[');
        if (peek(']')) {
            ++i_;
            return;
        }
        do {
            value();
        } while (more(']'));
    }

    // After an element: consume ',' (true) or the closing char (false).
    bool more(char close) {
        if (peek(',')) {
            ++i_;
            return true;
        }
        expect(close);
        return false;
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
        unsigned cp = 0;
        for (int k = 0; k < 4; ++k) {
            if (i_ >= s_.size() || !std::isxdigit(static_cast<unsigned char>(s_[i_]))) fail("bad \\u escape");
            char h = s_[i_++];
            cp = cp * 16 + static_cast<unsigned>(std::isdigit(static_cast<unsigned char>(h))
                                                     ? h - '0'
                                                     : std::tolower(static_cast<unsigned char>(h)) - 'a' + 10);
        }
        return cp;
    }

    std::string string() {
        expect('"');
        std::string out;
        while (true) {
            if (i_ >= s_.size()) fail("unterminated string");
            char c = s_[i_++];
            if (c == '"') return out;
            if (c != '\\') {
                out += c;
                continue;
            }
            if (i_ >= s_.size()) fail("unterminated string");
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
                default: fail("bad escape");
            }
        }
    }
};

}  // namespace

JsonValue parse_json(const std::string& text) {
    return Parser(text).parse();
}

}  // namespace svc
