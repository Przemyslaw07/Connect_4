#include "c4string.hpp"
#include "colors.hpp"

#include <iostream>

namespace c4game {
    void c4string::resizeUp(size_t addedSize){
        std::cout<<"start resizeing up from "<<ptrSize<<" to "<<ptrSize + addedSize<< "; block taking to this point: "<<ptrBlockAmount<<std::endl<<"ptr: ";
        std::cout.write(ptr, ptrSize) << std::endl;
        size_t neededBlockSize = blockNeeded(ptrSize + addedSize);
        if(neededBlockSize <= ptrBlockAmount){
            std::cout<<"resizeing up not needed"<<std::endl;
            ptrSize += addedSize;
            return;
        }
        std::cout<<"resizeing up needed; to: "<<neededBlockSize<<std::endl;
        size_t newPtrBlocks = std::bit_ceil(neededBlockSize);
        char* temp = new char[newPtrBlocks * BLOCKSIZE]; 
        if(ptr){
            memcpy(temp, ptr, ptrSize);
            delete [] ptr;
        }
        ptr = temp;
        ptrSize += addedSize;
        ptrBlockAmount = newPtrBlocks;
    }
    void c4string::resizeDown(size_t removedSize){
        std::cout<<"start resizeing down from "<<ptrSize<<" to "<<ptrSize - removedSize<< "; block taking to this point: "<<ptrBlockAmount<<std::endl<<"ptr: ";
        if(ptrSize == removedSize){
            clear();
            return;
        }else if(ptrSize < removedSize)
            throw std::runtime_error("Try to remove character outside of string");
        size_t neededBlockSize = blockNeeded(ptrSize - removedSize);
        if(neededBlockSize >= ptrBlockAmount){
            std::cout<<"resizeing down not needed"<<std::endl;
            ptrSize -= removedSize;
            return;
        }
        std::cout<<"resizeing down needed; to: "<<neededBlockSize<<std::endl;
        size_t newPtrBlocks = std::bit_ceil(neededBlockSize);
        char* temp = new char[newPtrBlocks * BLOCKSIZE]; 
        memcpy(temp, ptr, ptrSize - removedSize);
        delete [] ptr;
        ptr = temp;
        ptrSize -= removedSize;
        ptrBlockAmount = newPtrBlocks;
    }
    size_t c4string::blockNeeded(size_t newSize) const noexcept{
        return (newSize + BLOCKSIZE - 1) / BLOCKSIZE;
    }
    c4string::c4string() : ptrSize(0), ptrBlockAmount(0), ptr(nullptr){}
    c4string::c4string(size_t length) : ptrSize(length), ptrBlockAmount(std::bit_ceil(blockNeeded(length))), ptr(new char[ptrBlockAmount * BLOCKSIZE]){}
    c4string::c4string(const char* text, size_t length) : c4string(length){
        memcpy(ptr, text, length);
    }
    c4string::c4string(char character) : ptrSize(1), ptrBlockAmount(1), ptr(new char[BLOCKSIZE]){
        ptr[0] = character;
    }
    c4string::c4string(const std::string& string) : c4string(string.length()){
        memcpy(ptr, string.data(), ptrSize);
    }
    c4string::c4string(std::string&& string) noexcept : c4string(string.length()){
        memcpy(ptr, string.data(), ptrSize);
    }
    c4string::c4string(std::string_view sv) : c4string(sv.length()){
        memcpy(ptr, sv.data(), ptrSize);
    }
    c4string::c4string(const c4string& string) : c4string(string.length()){
        memcpy(ptr, string.ptr, ptrSize);
    }
    c4string::c4string(c4string&& string) noexcept : ptr(string.ptr), ptrSize(string.ptrSize), ptrBlockAmount(string.ptrBlockAmount){
        string.ptr = nullptr;
        string.ptrSize = 0;
        string.ptrBlockAmount = 0;
    }
    c4string::~c4string(){
        delete [] ptr;
        ptr = nullptr;
    }
    c4string& c4string::operator=(const c4string& rhs) {
        if (this == &rhs) 
            return *this;
        if (rhs.ptrSize > ptrBlockAmount * BLOCKSIZE) {
            delete[] ptr;
            ptrBlockAmount = std::bit_ceil(blockNeeded(rhs.ptrSize));
            ptr = new char[ptrBlockAmount * BLOCKSIZE];
        }
        ptrSize = rhs.ptrSize;
        memcpy(ptr, rhs.ptr, ptrSize);
        return *this;
    }
    c4string& c4string::operator=(c4string&& rhs) {
        if (this == &rhs) 
            return *this;
        delete[] ptr;
        ptr = rhs.ptr;
        ptrSize = rhs.ptrSize;
        ptrBlockAmount = rhs.ptrBlockAmount;

        rhs.ptr = nullptr;
        rhs.ptrSize = 0;
        rhs.ptrBlockAmount = 0;
        return *this;
    }
    c4string& c4string::operator=(const std::string& rhs){
        size_t size = rhs.length();
        if (size > ptrBlockAmount * BLOCKSIZE) {
            delete[] ptr;
            ptrBlockAmount = std::bit_ceil(blockNeeded(size));
            ptr = new char[ptrBlockAmount * BLOCKSIZE];
        }
        ptrSize = size;
        memcpy(ptr, rhs.data(), size);
        return *this;
    }
    c4string& c4string::operator=(std::string&& rhs){
        size_t size = rhs.length();
        if (size > ptrBlockAmount * BLOCKSIZE) {
            delete[] ptr;
            ptrBlockAmount = std::bit_ceil(blockNeeded(size));
            ptr = new char[ptrBlockAmount * BLOCKSIZE];
        }
        ptrSize = size;
        memcpy(ptr, rhs.data(), size);
        return *this;
    }
    c4string& c4string::operator=(char character){
        delete [] ptr;
        ptr = new char[BLOCKSIZE];
        ptr[0] = character;
        ptrSize = 1;
        ptrBlockAmount = 1;
        return *this;
    }
    c4string c4string::operator+(const c4string& rhs) const{
        size_t size = ptrSize + rhs.ptrSize;
        c4string result(size);
        memcpy(result.ptr, ptr, ptrSize);
        memcpy(result.ptr + ptrSize, rhs.ptr, rhs.ptrSize);
        return result;
    }
    c4string c4string::operator+(const std::string& rhs) const{
        size_t rsize = rhs.length();
        size_t size = ptrSize + rsize;
        c4string result(size);
        memcpy(result.ptr, ptr, ptrSize);
        memcpy(result.ptr + ptrSize, rhs.data(), rsize);
        return result;
    }
    c4string c4string::operator+(char rhs) const{
        size_t size = ptrSize + 1;
        c4string result(size);
        memcpy(result.ptr, ptr, ptrSize);
        result.ptr[ptrSize] = rhs;
        return result;
    }
    c4string& c4string::operator+=(const c4string& rhs){
        if(!rhs.ptr)
            return *this;
        size_t oldSize = ptrSize;
        resizeUp(rhs.ptrSize);
        memcpy(ptr + oldSize, rhs.ptr, rhs.ptrSize);
        return *this;
    }
    c4string& c4string::operator+=(const std::string& rhs){
        if(rhs.empty())
            return *this;
        size_t oldSize = ptrSize;
        size_t rhsSize = rhs.length();
        resizeUp(rhsSize);
        memcpy(ptr + oldSize, rhs.data(), rhsSize);
        return *this;
    }
    c4string& c4string::operator+=(char rhs){
        size_t oldSize = ptrSize;
        resizeUp(1);
        ptr[oldSize] = rhs;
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
    void c4string::clear() noexcept{
        delete [] ptr;
        ptr = nullptr;
        ptrSize = 0;
        ptrBlockAmount = 0;
    }
    c4string& c4string::erase(size_t index, size_t amount) noexcept(false){
        if(index + amount > ptrSize)
            throw std::runtime_error("Try to erase character outside of string");
        memmove(ptr + index, ptr + index + amount, ptrSize - index - amount);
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
        *this += setBGColor(color) + ' ';
        if(keepOldColor)
            *this += setBGColor(oldColor);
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
        memcpy(result.ptr, lhs.data(), lsize);
        memcpy(result.ptr + lsize, rhs.ptr, rsize);
        return result;
    }
    
    c4string operator+(char lhs, const c4string& rhs){
        size_t rsize = rhs.ptrSize;
        size_t size = rsize + 1;
        c4string result(size);
        result.ptr[0] = lhs;
        memcpy(result.ptr + 1, rhs.ptr, rsize);
        return result;
    }
    std::ostream& operator<<(std::ostream& os, const c4string& str){
        os.write(str.ptr, str.ptrSize);
        return os;
    }
    std::istream& operator>>(std::istream& is, c4string& str){
        std::string temp;
        is >> temp;
        str = temp;
        return is;
    }
    c4string to_string(int value){
        char buf[32];
        std::sprintf(buf, "%d", value);
        return c4string(buf);
    }
    c4string to_string(long value){
        char buf[32];
        std::sprintf(buf, "%ld", value);
        return c4string(buf);
    }
    c4string to_string(long long value){
        char buf[32];
        std::sprintf(buf, "%lld", value);
        return c4string(buf);
    }
    c4string to_string(unsigned value){
        char buf[32];
        std::sprintf(buf, "%u", value);
        return c4string(buf);
    }
    c4string to_string(unsigned long value){
        char buf[32];
        std::sprintf(buf, "%lu", value);
        return c4string(buf);
    }
    c4string to_string(unsigned long long value){
        char buf[32];
        std::sprintf(buf, "%llu", value);
        return c4string(buf);
    }
    c4string to_string(float value){
        char buf[64];
        std::sprintf(buf, "%f", value);
        return c4string(buf);
    }
    c4string to_string(double value){
        char buf[64];
        std::sprintf(buf, "%f", value);
        return c4string(buf);
    }
    c4string to_string(long double value){
        char buf[64];
        std::sprintf(buf, "%Lf", value);
        return c4string(buf);
    }
}// namespace c4game
