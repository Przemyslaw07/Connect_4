#include "c4string.hpp"
#include "colors.hpp"
#include <iostream>
#include <stdexcept>

namespace c4game {
    c4string::c4string() : ptr(nullptr), ptrSize(0){}
    c4string::c4string(const char* text, size_t length) : ptrSize{length}{
        ptr = new char[ptrSize];
        for(size_t i = 0; i < ptrSize; i++)
            ptr[i] = text[i];
    }
    c4string::c4string(char character) : ptrSize(1){
        ptr = new char[ptrSize];
        ptr[0] = character;
    }
    c4string::c4string(const std::string& string) : ptrSize(string.length()){
        ptr = new char[ptrSize];
        const char* stringData = string.data();
        for(size_t i = 0; i < ptrSize; i++)
            ptr[i] = stringData[i];
    }
    c4string::c4string(std::string&& string) : ptrSize(string.length()){
        const char* text = string.data();
        ptr = new char[ptrSize];
        for(size_t i = 0; i < ptrSize; i++)
            ptr[i] = text[i];
    }
    c4string::c4string(std::string_view sv) : ptrSize(sv.length()){
        ptr = new char[ptrSize];
        const char* stringData = sv.data();
        for(size_t i = 0; i < ptrSize; i++)
            ptr[i] = stringData[i];
    }
    c4string::c4string(const c4string& string) : ptrSize(string.length()){
        ptr = new char[ptrSize];
        const char* stringData = string.data();
        for(size_t i = 0; i < ptrSize; i++)
            ptr[i] = stringData[i];
    }
    c4string::c4string(c4string&& string) : ptrSize(string.length()){
        ptr = new char[ptrSize];
        for(size_t i = 0; i < ptrSize; i++)
            ptr[i] = string.ptr[i];
    }
    c4string::~c4string(){
        if(ptr){
            delete [] ptr;
            ptr = nullptr;
        }
    }
    c4string& c4string::operator=(const c4string& rhs){
        ptrSize = rhs.length();
        const char* rstring = rhs.data();
        if(ptr)
            delete [] ptr;
        ptr = new char[ptrSize];
        for(size_t i = 0; i < ptrSize; i++)
            ptr[i] = rstring[i];
        return *this;
    }
    c4string& c4string::operator=(c4string&& rhs){
        ptrSize = rhs.length();
        if(ptr)
            delete [] ptr;
        ptr = new char[ptrSize];
        for(size_t i = 0; i < ptrSize; i++)
            ptr[i] = rhs.ptr[i];
        return *this;
    }
    c4string& c4string::operator=(const std::string& rhs){
        ptrSize = rhs.length();
        const char* rstring = rhs.data();
        if(ptr)
            delete [] ptr;
        ptr = new char[ptrSize];
        for(size_t i = 0; i < ptrSize; i++)
            ptr[i] = rstring[i];
        return *this;
    }
    c4string& c4string::operator=(std::string&& rhs){
        ptrSize = rhs.length();
        if(ptr)
            delete [] ptr;
        const char* text = rhs.data();
        ptr = new char[ptrSize];
        for(size_t i = 0; i < ptrSize; i++)
            ptr[i] = text[i];
        return *this;
    }
    c4string& c4string::operator=(char character){
        ptrSize = 1;
        if(ptr)
            delete [] ptr;
        ptr = new char[ptrSize];
        ptr[0] = character;
        return *this;
    }
    c4string c4string::operator+(const c4string& rhs) const{
        size_t size = ptrSize + rhs.ptrSize;
        char* text = new char[size];
        for(size_t i = 0; i < ptrSize; i++)
            text[i] = ptr[i];
        for(size_t i = 0; i < rhs.ptrSize; i++)
            text[ptrSize + i] = rhs.ptr[i];
        return c4string(text, size);
    }
    c4string c4string::operator+(const std::string& rhs) const{
        size_t rsize = rhs.length();
        const char* rtext = rhs.data();
        size_t size = ptrSize + rsize;
        char* text = new char[size];
        for(size_t i = 0; i < ptrSize; i++)
            text[i] = ptr[i];
        for(size_t i = 0; i < rsize; i++)
            text[ptrSize + i] = rtext[i];
        return c4string(text, size);
    }
    c4string c4string::operator+(char rhs) const{
        size_t size = ptrSize + 1;
        char* text = new char[size];
        for(size_t i = 0; i < ptrSize; i++)
            text[i] = ptr[i];
        text[ptrSize] = rhs;
        return c4string(text, size);
    }
    c4string& c4string::operator+=(const c4string& rhs){
        if(!rhs.ptr)
            return *this;
        char* temp = new char[ptrSize + rhs.ptrSize];
        for(size_t i = 0; i < ptrSize; i++)
            temp[i] = ptr[i];
        for(size_t i = 0; i < rhs.ptrSize; i++)
            temp[ptrSize + i] = rhs.ptr[i];
        ptrSize += rhs.ptrSize;
        if(ptr)
            delete [] ptr;
        ptr = temp;
        return *this;
    }
    c4string& c4string::operator+=(const std::string& rhs){
        if(rhs.empty())
            return *this;
        size_t rsize = rhs.length();
        const char* rtext = rhs.data();
        char* temp = new char[ptrSize + rsize];
        for(size_t i = 0; i < ptrSize; i++)
            temp[i] = ptr[i];
        for(size_t i = 0; i < rsize; i++)
            temp[ptrSize + i] = rtext[i];
        ptrSize += rsize;
        if(ptr)
            delete [] ptr;
        ptr = temp;
        return *this;
    }
    c4string& c4string::operator+=(char rhs){
        char* temp = new char[++ptrSize];
        for(size_t i = 0; i < ptrSize - 1; i++)
            temp[i] = ptr[i];
        temp[ptrSize - 1] = rhs;
        if(ptr)
            delete [] ptr;
        ptr = temp;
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
    void c4string::clear(){
        if(ptr){
            delete [] ptr;
            ptr = nullptr;
        }
        ptrSize = 0;
    }
    bool c4string::empty(){
        return ptrSize == 0;
    }
    c4string& c4string::erase(size_t index, size_t amount){
        if(index + amount > ptrSize)
            throw std::runtime_error("Try to erase character outside of string");
        char* temp = new char[ptrSize - amount];
        for(size_t i = 0; i < index; i++)
            temp[i] = ptr[i];
        for(size_t i = index; i < ptrSize - amount; i++)
            temp[i] = ptr[amount + i];
        if(ptr)
            delete [] ptr;
        ptr = temp;
        ptrSize -= amount;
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
        const char* ltext = lhs.data();
        size_t size = lsize  + rhs.ptrSize;
        char* text = new char[size];
        for(size_t i = 0; i < lsize; i++)
            text[i] = ltext[i];
        for(size_t i = 0; i < rhs.ptrSize; i++)
            text[lsize + i] = rhs.ptr[i];
        return c4string(text, size);
    }
    
    c4string operator+(char lhs, const c4string& rhs){
        size_t size = rhs.ptrSize + 1;
        char* text = new char[size];
        text[0] = lhs;
        for(size_t i = 1; i < size; i++)
            text[i] = rhs.ptr[i - 1];
        return c4string(text, size);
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
