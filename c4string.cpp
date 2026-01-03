#include "c4string.hpp"
#include "colors.hpp"

#include <iostream>

namespace c4game {
    void c4string::resizeUp(size_t addedSize){
        size_t oldSize = ptrSize;
        ptrSize += addedSize;
        if(isSSO){
            if(ptrSize <= SSOSIZE)
                return;
            char* temp = new char[BLOCKSIZE];
            memcpy(temp, sso, oldSize);
            heap.ptrBlockAmount = 1;
            heap.ptr = temp;
            isSSO = false;
        }
        size_t neededBlockSize = blockNeeded(ptrSize);
        if(neededBlockSize <= heap.ptrBlockAmount)
            return;
        size_t newPtrBlocks = std::bit_ceil(neededBlockSize);
        char* temp = new char[newPtrBlocks * BLOCKSIZE]; 
        if(heap.ptr){
            memcpy(temp, heap.ptr, oldSize);
            delete []heap. ptr;
        }
        heap.ptr = temp;
        heap.ptrBlockAmount = newPtrBlocks;
    }
    void c4string::resizeDown(size_t removedSize){
        if(ptrSize == removedSize){
            clear();
            return;
        }else if(ptrSize < removedSize)
            throw std::out_of_range("Try to remove character outside of string");
        ptrSize -= removedSize;
        if(isSSO)
            return;
        if(ptrSize <= SSOSIZE){
            char* temp = heap.ptr;
            heap.ptr = nullptr;
            memcpy(sso, temp, ptrSize);
            delete [] temp;
            isSSO = true;
            return;
        }
        size_t neededBlockSize = blockNeeded(ptrSize);
        if(neededBlockSize >= heap.ptrBlockAmount)
            return;
        size_t newPtrBlocks = std::bit_ceil(neededBlockSize);
        char* temp = new char[newPtrBlocks * BLOCKSIZE]; 
        memcpy(temp, heap.ptr, ptrSize);
        delete [] heap.ptr;
        heap.ptr = temp;
        heap.ptrBlockAmount = newPtrBlocks;
    }
    size_t c4string::blockNeeded(size_t newSize) const noexcept{
        return (newSize + BLOCKSIZE - 1) / BLOCKSIZE;
    }
    c4string::c4string() : ptrSize(0), isSSO(true){}
    c4string::c4string(size_t length) : ptrSize(length){
        if(length <= SSOSIZE){
            isSSO = true;
            return;
        }
        isSSO = false;
        heap.ptrBlockAmount = std::bit_ceil(blockNeeded(length));
        heap.ptr = new char[heap.ptrBlockAmount * BLOCKSIZE];
    }
    c4string::c4string(const char* text, size_t length) : c4string(length){
        memcpy(data(), text, length);
    }
    c4string::c4string(char character) : ptrSize(1), isSSO(true){
        data()[0] = character;
    }
    c4string::c4string(const std::string& string) : c4string(string.length()){
        memcpy(data(), string.data(), ptrSize);
    }
    c4string::c4string(std::string&& string) noexcept : c4string(string.length()){
        memcpy(data(), string.data(), ptrSize);
    }
    c4string::c4string(std::string_view sv) : c4string(sv.length()){
        memcpy(data(), sv.data(), ptrSize);
    }
    c4string::c4string(const c4string& string) : c4string(string.length()){
        memcpy(data(), string.data(), ptrSize);
    }
    c4string::c4string(c4string&& string) noexcept : ptrSize(string.ptrSize), isSSO(string.isSSO){
        string.ptrSize = 0;
        if(isSSO)
            memcpy(sso, string.sso, ptrSize);
        else{
            heap.ptr = string.heap.ptr; 
            heap.ptrBlockAmount = string.heap.ptrBlockAmount; 
            string.heap.ptr = nullptr; 
            string.heap.ptrBlockAmount = 0;
        }
        string.isSSO = true;
        string.ptrSize = 0;
    }
    c4string::~c4string(){
        if(!isSSO){
            delete [] heap.ptr;
            heap.ptr = nullptr;
        }
    }
    c4string& c4string::operator=(const c4string& rhs) {
        if (this == &rhs) 
            return *this;
        if(rhs.isSSO && !isSSO){
            delete[] heap.ptr;
            isSSO = rhs.isSSO;
        }
        if(!rhs.isSSO && isSSO){
            heap.ptr = nullptr;
            heap.ptrBlockAmount = 0;
            isSSO = rhs.isSSO;
        }
        if (!rhs.isSSO && rhs.ptrSize > heap.ptrBlockAmount * BLOCKSIZE) {
            delete[] heap.ptr;
            heap.ptrBlockAmount = std::bit_ceil(blockNeeded(rhs.ptrSize));
            heap.ptr = new char[heap.ptrBlockAmount * BLOCKSIZE];
        }
        ptrSize = rhs.ptrSize;
        memcpy(data(), rhs.data(), ptrSize);
        return *this;
    }
    c4string& c4string::operator=(c4string&& rhs) {
        if (this == &rhs) 
            return *this;
        if(rhs.isSSO && !isSSO){
            delete[] heap.ptr;
            isSSO = rhs.isSSO;
        }
        if(!rhs.isSSO && isSSO){
            heap.ptr = nullptr;
            heap.ptrBlockAmount = 0;
            isSSO = rhs.isSSO;
        }
        ptrSize = rhs.ptrSize;
        if(rhs.isSSO)
            memcpy(sso, rhs.sso, ptrSize);
        else{
            delete[] heap.ptr;
            heap.ptr = rhs.heap.ptr;
            heap.ptrBlockAmount = rhs.heap.ptrBlockAmount;
            rhs.heap.ptr = nullptr;
            rhs.heap.ptrBlockAmount = 0;
        }
        rhs.ptrSize = 0;
        return *this;
    }
    c4string& c4string::operator=(const std::string& rhs){
        size_t size = rhs.length();
        ptrSize = size;
        if(size <= SSOSIZE){
            memcpy(sso, rhs.data(), size);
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
        memcpy(heap.ptr, rhs.data(), size);
        return *this;
    }
    c4string& c4string::operator=(std::string&& rhs){
        size_t size = rhs.length();
        ptrSize = size;
        if(size <= SSOSIZE){
            memcpy(sso, rhs.data(), size);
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
        memcpy(heap.ptr, rhs.data(), size);
        return *this;
    }
    c4string& c4string::operator=(char rhs){
        if(!isSSO)
            delete [] heap.ptr;
        sso[0] = rhs;
        ptrSize = 1;
        isSSO = true;
        return *this;
    }
    c4string c4string::operator+(const c4string& rhs) const{
        size_t size = ptrSize + rhs.ptrSize;
        c4string result(size);
        memcpy(result.data(), data(), ptrSize);
        memcpy(result.data() + ptrSize, rhs.data(), rhs.ptrSize);
        return result;
    }
    c4string c4string::operator+(const std::string& rhs) const{
        size_t rsize = rhs.length();
        size_t size = ptrSize + rsize;
        c4string result(size);
        memcpy(result.data(), data(), ptrSize);
        memcpy(result.data() + ptrSize, rhs.data(), rsize);
        return result;
    }
    c4string c4string::operator+(char rhs) const{
        size_t size = ptrSize + 1;
        c4string result(size);
        memcpy(result.data(), data(), ptrSize);
        result.data()[ptrSize] = rhs;
        return result;
    }
    c4string& c4string::operator+=(const c4string& rhs){
        if(rhs.ptrSize == 0)
            return *this;
        size_t oldSize = ptrSize;
        resizeUp(rhs.ptrSize);
        memcpy(data() + oldSize, rhs.data(), rhs.ptrSize);
        return *this;
    }
    c4string& c4string::operator+=(const std::string& rhs){
        if(rhs.empty())
            return *this;
        size_t oldSize = ptrSize;
        size_t rhsSize = rhs.length();
        resizeUp(rhsSize);
        memcpy(data() + oldSize, rhs.data(), rhsSize);
        return *this;
    }
    c4string& c4string::operator+=(char rhs){
        size_t oldSize = ptrSize;
        resizeUp(1);
        data()[oldSize] = rhs;
        return *this;
    }
    c4string& c4string::append(const c4string& rhs){
        *this += rhs;
        return *this;
    }
    c4string& c4string::append(const std::string& rhs){
        *this += rhs;
        return *this;
    }
    c4string& c4string::push_back(char rhs){
        *this += rhs;
        return *this;
    }
    int c4string::compare(const c4string& rhs) const noexcept{
        size_t min = (ptrSize <= rhs.ptrSize ? ptrSize : rhs.ptrSize);
        if(min > 0){
             int result = memcmp(data(), rhs.data(), min); 
             if (result != 0) 
                return result; 
        }
        if (ptrSize < rhs.ptrSize) return -1; 
        if (ptrSize > rhs.ptrSize) return 1;
        return 0;
    }
    void c4string::clear() noexcept{
        if(!isSSO){
            delete [] heap.ptr;
            isSSO = true;
        }
        ptrSize = 0;
    }
    c4string& c4string::erase(size_t index, size_t amount) noexcept(false){
        if(index + amount > ptrSize)
            throw std::out_of_range("Try to erase character outside of string");
        if(amount == 0)
            return *this;
        memmove(data() + index, data() + index + amount, ptrSize - index - amount);
        resizeDown(amount);
        return *this;
    }
    c4string& c4string::setBGColor(colors::BGColors color){
        *this += colors::setBGColor(color);
        return *this;
    }
    c4string& c4string::setTextColor(colors::TextColors color){
        *this += colors::setTextColor(color);
        return *this;
    }
    c4string& c4string::resetColors(){
        *this += colors::resetTerminalColors();
        return *this;
    }
    c4string& c4string::addBreakLine(){
        *this += '\n';
        return *this;
    }
    c4string& c4string::addSpace(colors::BGColors color, bool keepOldColor){
        colors::BGColors oldColor = colors::currentBGColor;
        *this += colors::setBGColor(color) + ' ';
        if(keepOldColor)
            *this += colors::setBGColor(oldColor);
        return *this;
    }
    c4string& c4string::addSpace(colors::BGColors* color, bool keepOldColor){
        if(color)
            return addSpace(*color, keepOldColor);
        *this += ' ';
        return *this;
    }
    c4string operator+(const std::string& lhs, const c4string& rhs){
        size_t lsize = lhs.length();
        size_t rsize = rhs.ptrSize;
        size_t size = lsize + rsize;
        c4string result(size);
        memcpy(result.data(), lhs.data(), lsize);
        memcpy(result.data() + lsize, rhs.data(), rsize);
        return result;
    }
    
    c4string operator+(char lhs, const c4string& rhs){
        size_t rsize = rhs.ptrSize;
        size_t size = rsize + 1;
        c4string result(size);
        result.data()[0] = lhs;
        memcpy(result.data() + 1, rhs.data(), rsize);
        return result;
    }
    std::ostream& operator<<(std::ostream& os, const c4string& str){
        os.write(str.data(), str.ptrSize);
        return os;
    }
    c4string to_string(int value){
        char buf[32];
        size_t amount = std::sprintf(buf, "%d", value);
        return c4string(buf, amount);
    }
    c4string to_string(long value){
        char buf[32];
        size_t amount = std::sprintf(buf, "%ld", value);
        return c4string(buf, amount);
    }
    c4string to_string(long long value){
        char buf[32];
        size_t amount = std::sprintf(buf, "%lld", value);
        return c4string(buf, amount);
    }
    c4string to_string(unsigned value){
        char buf[32];
        size_t amount = std::sprintf(buf, "%u", value);
        return c4string(buf, amount);
    }
    c4string to_string(unsigned long value){
        char buf[32];
        size_t amount = std::sprintf(buf, "%lu", value);
        return c4string(buf, amount);
    }
    c4string to_string(unsigned long long value){
        char buf[32];
        size_t amount = std::sprintf(buf, "%llu", value);
        return c4string(buf, amount);
    }
    c4string to_string(float value){
        char buf[64];
        size_t amount = std::sprintf(buf, "%f", value);
        return c4string(buf, amount);
    }
    c4string to_string(double value){
        char buf[64];
        size_t amount = std::sprintf(buf, "%f", value);
        return c4string(buf, amount);
    }
    c4string to_string(long double value){
        char buf[64];
        size_t amount = std::sprintf(buf, "%Lf", value);
        return c4string(buf, amount);
    }
}// namespace c4game
