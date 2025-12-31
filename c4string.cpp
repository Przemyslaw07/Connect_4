#include "c4string.hpp"
#include "colors.hpp"

namespace c4game {
    c4string::c4string() : data() {}
    c4string::c4string(const char* text) : data(text) {}
    c4string::c4string(char character) : data(1, character) {}
    c4string::c4string(const std::string& string) : data(string) {}
    c4string::c4string(std::string&& string) : data(std::move(string)) {}
    c4string::c4string(std::string_view sv) : data(sv) {}
    c4string::c4string(const c4string& string) : data(string.data) {}
    c4string::c4string(c4string&& string) : data(std::move(string.data)) {}
    c4string& c4string::operator=(const c4string& rhs) {
        data = rhs.data;
        return *this;
    }
    c4string& c4string::operator=(c4string&& rhs) {
        data = std::move(rhs.data);
        return *this;
    }
    c4string& c4string::operator=(const std::string& rhs) {
        data = rhs;
        return *this;
    }
    c4string& c4string::operator=(std::string&& rhs) {
        data = std::move(rhs);
        return *this;
    }
    c4string& c4string::operator=(const char* text) {
        data = text;
        return *this;
    }
    c4string& c4string::operator=(char character) {
        data = character;
        return *this;
    }
    template<int N>
    c4string& c4string::operator=(const char (&text)[N]) {
        data.assign(text, N - 1);
        return *this;
    }
    c4string c4string::operator+(const c4string& rhs) const {
        return c4string(data + rhs.data);
    }
    c4string c4string::operator+(const std::string& rhs) const {
        return c4string(data + rhs);
    }
    c4string c4string::operator+(const char* rhs) const {
        return c4string(data + rhs);
    }
    c4string c4string::operator+(char rhs) const {
        return c4string(data + rhs);
    }
    template<int N>
    c4string c4string::operator+(const char (&rhs)[N]) const {
        return c4string(data + std::string(rhs, N - 1));
    }
    c4string& c4string::operator+=(const c4string& rhs) {
        data += rhs.data;
        return *this;
    }
    c4string& c4string::operator+=(const std::string& rhs) {
        data += rhs;
        return *this;
    }
    c4string& c4string::operator+=(const char* rhs) {
        data += rhs;
        return *this;
    }
    c4string& c4string::operator+=(char rhs) {
        data += rhs;
        return *this;
    }
    template<int N>
    c4string& c4string::operator+=(const char (&rhs)[N]) {
        data.append(rhs, N - 1);
        return *this;
    }
    c4string& c4string::setBGColor(colors::BGColors color) {
        data.append(static_cast<std::string>(colors::setBGColor(color)));
        return *this;
    }
    c4string& c4string::setTextColor(colors::TextColors color) {
        data.append(static_cast<std::string>(colors::setTextColor(color)));
        return *this;
    }
    c4string& c4string::resetColors() {
        data.append(static_cast<std::string>(colors::resetTerminalColors()));
        return *this;
    }
    c4string& c4string::addBreakLine() {
        data.push_back('\n');
        return *this;
    }
    c4string& c4string::addSpace(colors::BGColors* color, bool keepOldColor) {
        colors::BGColors oldColor = colors::currentBGColor;
        if(color)
            data.append(static_cast<std::string>(setBGColor(*color)));
        data.push_back(' ');
        if(keepOldColor && color)
            data.append(static_cast<std::string>(setBGColor(oldColor)));
        return *this;
    }
    c4string operator+(const std::string& lhs, const c4string& rhs) {
        return c4string(lhs + rhs.str());
    }
    c4string operator+(const char* lhs, const c4string& rhs) {
        return c4string(std::string(lhs) + rhs.str());
    }
    c4string operator+(char lhs, const c4string& rhs) {
        return c4string(std::string(1, lhs) + rhs.str());
    }
    std::ostream& operator<<(std::ostream& os, const c4string& s) {
        os << s.str();
        return os;
    }
    std::istream& operator>>(std::istream& is, c4string& s) {
        std::string temp;
        is >> temp;
        s = temp;
        return is;
    }
} // namespace c4game
