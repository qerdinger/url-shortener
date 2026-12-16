#include "json.hpp"

#include <cctype>
#include <cstring>
#include <stdexcept>

namespace json {
namespace {

class Parser {
public:
    explicit Parser(const std::string& s) : s_(s) {}

    std::map<std::string, std::string> parseTop() {
        ws();
        if (peek() != '{') fail("Expected a JSON object");
        std::map<std::string, std::string> out;
        object(&out, 0);
        ws();
        if (i_ != s_.size()) fail("Unexpected trailing content");
        return out;
    }

private:
    const std::string& s_;
    size_t i_ = 0;

    [[noreturn]] void fail(const char* msg) const { throw std::runtime_error(msg); }
    char peek() const { return i_ < s_.size() ? s_[i_] : '\0'; }
    void ws() {
        while (i_ < s_.size() && (s_[i_] == ' ' || s_[i_] == '\t' ||
                                  s_[i_] == '\n' || s_[i_] == '\r'))
            ++i_;
    }
    void expect(char c) {
        if (peek() != c) fail("Unexpected character");
        ++i_;
    }

    void value(int depth, std::string* strOut) {
        if (depth > 64) fail("Nesting too deep");
        ws();
        char c = peek();
        if (c == '{') {
            object(nullptr, depth + 1);
        } else if (c == '[') {
            array(depth + 1);
        } else if (c == '"') {
            std::string v = string();
            if (strOut) *strOut = v;
        } else if (c == '-' || std::isdigit(static_cast<unsigned char>(c))) {
            number();
        } else if (!literal("true") && !literal("false") && !literal("null")) {
            fail("Unexpected token");
        }
    }

    bool literal(const char* word) {
        size_t n = std::strlen(word);
        if (s_.compare(i_, n, word) != 0) return false;
        i_ += n;
        return true;
    }

    void number() {
        if (peek() == '-') ++i_;
        if (!std::isdigit(static_cast<unsigned char>(peek()))) fail("Bad number");
        while (std::isdigit(static_cast<unsigned char>(peek()))) ++i_;
        if (peek() == '.') {
            ++i_;
            if (!std::isdigit(static_cast<unsigned char>(peek()))) fail("Bad number");
            while (std::isdigit(static_cast<unsigned char>(peek()))) ++i_;
        }
    }

    void array(int depth) {
        expect('[');
        ws();
        if (peek() == ']') {
            ++i_;
            return;
        }
        for (;;) {
            value(depth, nullptr);
            ws();
            if (peek() == ',') {
                ++i_;
                continue;
            }
            expect(']');
            return;
        }
    }

    // If `members` is non-null, string-valued members are recorded.
    void object(std::map<std::string, std::string>* members, int depth) {
        expect('{');
        ws();
        if (peek() == '}') {
            ++i_;
            return;
        }
        for (;;) {
            ws();
            if (peek() != '"') fail("Expected a member name");
            std::string key = string();
            ws();
            expect(':');
            std::string v;
            ws();
            bool isString = peek() == '"';
            value(depth, &v);
            if (members && isString) (*members)[key] = v;
            ws();
            if (peek() == ',') {
                ++i_;
                continue;
            }
            expect('}');
            return;
        }
    }

    std::string string() {
        expect('"');
        std::string out;
        for (;;) {
            if (i_ >= s_.size()) fail("Unterminated string");
            char c = s_[i_++];
            if (c == '"') return out;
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
                case 'u': unicode(&out); break;
                default: fail("Bad escape");
            }
        }
    }

    void unicode(std::string* out) {
        if (i_ + 4 > s_.size()) fail("Bad unicode escape");
        unsigned cp = 0;
        for (int k = 0; k < 4; ++k) {
            char h = s_[i_++];
            cp <<= 4;
            if (h >= '0' && h <= '9') cp |= h - '0';
            else if (h >= 'a' && h <= 'f') cp |= h - 'a' + 10;
            else if (h >= 'A' && h <= 'F') cp |= h - 'A' + 10;
            else fail("Bad unicode escape");
        }
        if (cp < 0x80) {
            *out += static_cast<char>(cp);
        } else if (cp < 0x800) {
            *out += static_cast<char>(0xC0 | (cp >> 6));
            *out += static_cast<char>(0x80 | (cp & 0x3F));
        } else {
            *out += static_cast<char>(0xE0 | (cp >> 12));
            *out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
            *out += static_cast<char>(0x80 | (cp & 0x3F));
        }
    }
};

}  // namespace

std::map<std::string, std::string> parseObjectStrings(const std::string& text) {
    return Parser(text).parseTop();
}

}  // namespace json
