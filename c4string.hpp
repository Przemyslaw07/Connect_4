#pragma once

#include <string>

namespace c4game {
    //Forward declarations
    namespace colors{
        enum struct BGColors;
        enum struct TextColors;
    }
    //declarations
    class c4string {
        private:
            std::string data;
        public:
            c4string();
            c4string(const char* text);
            c4string(char character);
            c4string(const std::string& string);
            c4string(std::string&& string);
            c4string(std::string_view sv);
            c4string(const c4string& string);
            c4string(c4string&& string);

            const std::string& str() const noexcept { return data; }
            std::string& str() noexcept { return data; }

            explicit operator std::string() const { return data; }

            c4string& operator=(const c4string& rhs);
            c4string& operator=(c4string&& rhs);
            c4string& operator=(const std::string& rhs);
            c4string& operator=(std::string&& rhs);
            c4string& operator=(const char* text);
            c4string& operator=(char character);
            template<int N>
            c4string& operator=(const char (&text)[N]);

            c4string operator+(const c4string& rhs) const;
            c4string operator+(const std::string& rhs) const;
            c4string operator+(const char* rhs) const;
            c4string operator+(char rhs) const;
            template<int N>
            c4string operator+(const char (&rhs)[N]) const;

            c4string& operator+=(const c4string& rhs);
            c4string& operator+=(const std::string& rhs);
            c4string& operator+=(const char* rhs);
            c4string& operator+=(char rhs);
            template<int N>
            c4string& operator+=(const char (&rhs)[N]);

            c4string& setBGColor(colors::BGColors color);
            c4string& setTextColor(colors::TextColors color);
            c4string& resetColors();
            c4string& addBreakLine();
            c4string& addSpace(colors::BGColors* color, bool keepOldColor = false);
            void clear() { data.clear(); }
            bool empty() { return data.empty(); }
            c4string& erase(size_t index, size_t count) { data.erase(index, count); return *this; }
            size_t size() {return data.size(); }
    };
    c4string operator+(const std::string& lhs, const c4string& rhs);
    c4string operator+(const char* lhs, const c4string& rhs);
    c4string operator+(char lhs, const c4string& rhs);
    std::ostream& operator<<(std::ostream& os, const c4string& s);
    std::istream& operator>>(std::istream& is, c4string& s);
} // namespace c4game
