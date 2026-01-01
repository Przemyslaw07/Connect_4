#pragma once

#include <string>

//Forward declarations
namespace c4game {
    namespace colors{
        enum struct BGColors;
        enum struct TextColors;
    }
}
//declarations
namespace c4game {
    class c4string {
        private:
            //static constexpr size_t BLOCK = 64;
            char* ptr;
            size_t ptrSize;
            //size_t ptrBlockAmount;
        public:
            c4string();
            c4string(const char* text, size_t length);
            template<size_t N>
            c4string(const char (&text)[N]) : ptrSize(N - 1){
                ptr = new char[ptrSize];
                for(size_t i = 0; i < ptrSize; i++)
                    ptr[i] = text[i];
            }
            c4string(char character);
            c4string(const std::string& string);
            c4string(std::string&& string);
            c4string(std::string_view sv);
            c4string(const c4string& string);
            c4string(c4string&& string);
            ~c4string();

            inline const char* data() const noexcept{ return (ptr ? ptr : nullptr); }
            inline char* data() noexcept{ return (ptr ? ptr : nullptr); }

            c4string& operator=(const c4string& rhs);
            c4string& operator=(c4string&& rhs);
            c4string& operator=(const std::string& rhs);
            c4string& operator=(std::string&& rhs);
            template<size_t N>
            c4string& operator=(const char (&text)[N]){
                ptrSize = N - 1;
                if(ptr)
                    delete [] ptr;
                ptr = new char[ptrSize];
                for(size_t i = 0; i < ptrSize; i++)
                    ptr[i] = text[i];
                return *this;
            }
            c4string& operator=(char character);

            c4string operator+(const c4string& rhs) const;
            c4string operator+(const std::string& rhs) const;
            template<size_t N>
            c4string operator+(const char (&rhs)[N]) const{
                size_t size = ptrSize + N - 1;
                char* text = new char[size];
                for(size_t i = 0; i < ptrSize; i++)
                    text[i] = ptr[i];
                for(size_t i = 0; i < N - 1; i++)
                    text[ptrSize + i] = rhs[i];
                return c4string(text, size);
            }
            c4string operator+(char rhs) const;

            c4string& operator+=(const c4string& rhs);
            c4string& operator+=(const std::string& rhs);
            template<size_t N>
            c4string& operator+=(const char (&rhs)[N]){
                if(N - 1 == 0)
                    return *this;
                char* temp = new char[ptrSize + N - 1];
                for(size_t i = 0; i < ptrSize; i++)
                    temp[i] = ptr[i];
                for(size_t i = 0; i < N - 1; i++)
                    temp[ptrSize + i] = rhs[i];
                ptrSize += N - 1;
                if(ptr)
                    delete [] ptr;
                ptr = temp;
                return *this;
            }
            c4string& operator+=(char rhs);

            c4string& append(const c4string& rhs);
            c4string& append(const std::string& rhs);
            template<size_t N>
            c4string& append(const char rhs[N]){
                *this += rhs;
                return *this;
            }
            c4string& push_back(char rhs);

            friend c4string operator+(const std::string& lhs, const c4string& rhs);
            template<size_t N>
            friend c4string operator+(const char lhs[N], const c4string& rhs){
                size_t size = N - 1  + rhs.ptrSize;
                char* text = new char[size];
                for(size_t i = 0; i < N - 1; i++)
                    text[i] = lhs[i];
                for(size_t i = 0; i < rhs.ptrSize; i++)
                    text[N - 1 + i] = rhs.ptr[i];
                return c4string(text, size);
            }
            friend c4string operator+(char lhs, const c4string& rhs);
            friend std::ostream& operator<<(std::ostream& os, const c4string& s);
            friend std::istream& operator>>(std::istream& is, c4string& s);
            
            void clear();
            bool empty();
            c4string& erase(size_t index, size_t amount = 1);
            inline size_t length() const noexcept{ return ptrSize; }

            c4string& setBGColor(colors::BGColors color);
            c4string& setTextColor(colors::TextColors color);
            c4string& resetColors();
            c4string& addBreakLine();
            c4string& addSpace(colors::BGColors color, bool keepOldColor = false);
            c4string& addSpace(colors::BGColors* color = nullptr, bool keepOldColor = false);
    };
    c4string to_string(int value);
    c4string to_string(long value);
    c4string to_string(long long value);
    c4string to_string(unsigned value);
    c4string to_string(unsigned long value);
    c4string to_string(unsigned long long value);
    c4string to_string(float value);
    c4string to_string(double value);
    c4string to_string(long double value);

} // namespace c4game
