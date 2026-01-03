#pragma once

#include <cstddef>
#include <cstring>
#include <string>
#include <string_view>
#include <bit>
#include <stdexcept>
#include <iosfwd>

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
            static constexpr size_t BLOCKSIZE = 64;
            static constexpr size_t SSOSIZE = 22;
            union
            {
                char sso[SSOSIZE];
                struct {
                    char* ptr;
                    size_t ptrBlockAmount;
                } heap;
            };
            bool isSSO;
            size_t ptrSize;
            void resizeUp(size_t addedSize);
            void resizeDown(size_t removedSize);
            size_t blockNeeded(size_t newSize) const noexcept;
        public:
            c4string();
            c4string(size_t length);
            c4string(const char* text, size_t length);
            template<size_t N>
            c4string(const char (&text)[N]) : c4string(N - 1){
                memcpy(data(), text, ptrSize);
            }
            c4string(char character);
            c4string(const std::string& string);
            c4string(std::string&& string) noexcept;
            c4string(std::string_view sv);
            c4string(const c4string& string);
            c4string(c4string&& string) noexcept;
            ~c4string();

            inline const char* data() const noexcept{ return isSSO ? sso : heap.ptr; }
            inline char* data() noexcept{ return isSSO ? sso : heap.ptr; }

            c4string& operator=(const c4string& rhs);
            c4string& operator=(c4string&& rhs);
            c4string& operator=(const std::string& rhs);
            c4string& operator=(std::string&& rhs);
            template<size_t N>
            c4string& operator=(const char (&rhs)[N]){
                size_t size = N - 1;
                ptrSize = size;
                if(size <= SSOSIZE){
                    memcpy(sso, rhs, size);
                    isSSO = true;
                    return *this;
                }
                if(isSSO){
                    heap.ptr = nullptr;
                    heap.ptrBlockAmount = 0;
                    isSSO = false;
                }
                if (size > heap.ptrBlockAmount * BLOCKSIZE) {
                    delete[] heap.ptr;
                    heap.ptrBlockAmount = std::bit_ceil(blockNeeded(size));
                    heap.ptr = new char[heap.ptrBlockAmount * BLOCKSIZE];
                }
                memcpy(heap.ptr, rhs, size);
                return *this;
            }
            c4string& operator=(char rhs);

            c4string operator+(const c4string& rhs) const;
            c4string operator+(const std::string& rhs) const;
            template<size_t N>
            c4string operator+(const char (&rhs)[N]) const{
                size_t rsize = N - 1;
                size_t size = ptrSize + rsize;
                c4string result(size);
                memcpy(result.data(), data(), ptrSize);
                memcpy(result.data() + ptrSize, rhs, rsize);
                return result;
            }
            c4string operator+(char rhs) const;

            c4string& operator+=(const c4string& rhs);
            c4string& operator+=(const std::string& rhs);
            template<size_t N>
            c4string& operator+=(const char (&rhs)[N]){
                size_t rhsSize = N - 1;
                if(rhsSize == 0)
                    return *this;
                size_t oldSize = ptrSize;
                resizeUp(rhsSize);
                memcpy(data() + oldSize, rhs, rhsSize);
                return *this;
            }
            c4string& operator+=(char rhs);
            inline bool operator==(const c4string& rhs) const noexcept{ return compare(rhs) == 0; }
            inline bool operator!=(const c4string& rhs) const noexcept{ return compare(rhs) != 0; }
            inline bool operator>(const c4string& rhs) const noexcept{ return compare(rhs) > 0; }
            inline bool operator<(const c4string& rhs) const noexcept{ return compare(rhs) < 0; }
            inline bool operator>=(const c4string& rhs) const noexcept{ return compare(rhs) >= 0; }
            inline bool operator<=(const c4string& rhs) const noexcept{ return compare(rhs) <= 0; }

            inline char operator[](size_t index) const{ return at(index); }
            inline char& operator[](size_t index){  return at(index); }
            c4string& append(const c4string& rhs);
            c4string& append(const std::string& rhs);
            template<size_t N>
            c4string& append(const char (&rhs)[N]){
                *this += rhs;
                return *this;
            }
            c4string& push_back(char rhs);
            int compare(const c4string& rhs) const noexcept;
            inline char at(size_t index) const{
                if(index >= ptrSize)
                    throw(std::out_of_range("c4string: index out of range"));
                return data()[index]; 
            }
            inline char& at(size_t index){
                if(index >= ptrSize)
                    throw(std::out_of_range("c4string: index out of range"));
                return data()[index]; 
                }
            inline std::string to_std_string() const { return std::string(data(), ptrSize); }

            friend c4string operator+(const std::string& lhs, const c4string& rhs);
            template<size_t N>
            friend c4string operator+(const char (&lhs)[N], const c4string& rhs){
                size_t lsize = N - 1;
                size_t rsize = rhs.ptrSize;
                size_t size = lsize + rsize;
                c4string result(size);
                memcpy(result.data(), lhs, lsize);
                memcpy(result.data() + lsize, rhs.data(), rsize);
                return result;
            }
            friend c4string operator+(char lhs, const c4string& rhs);
            friend std::ostream& operator<<(std::ostream& os, const c4string& s);
            friend std::istream& operator>>(std::istream& is, c4string& s);
            
            void clear() noexcept;
            inline bool empty() const noexcept{ return ptrSize == 0; }
            c4string& erase(size_t index, size_t amount = 1) noexcept(false);
            inline size_t length() const noexcept{ return ptrSize; }
            inline size_t size() const noexcept{ return ptrSize; }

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
