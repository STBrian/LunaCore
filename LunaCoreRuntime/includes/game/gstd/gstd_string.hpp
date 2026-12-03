#pragma once

#include "game/cgstdio.hpp"
#include "game/types.h"

#include <string>
#include <string.h>
#include <cstddef>
#include <cstdint>
#include <utility>

namespace gstd { // to follow rairai's implementation
    class string {
    public:
        char* data = nullptr;

        static constexpr size_t npos = static_cast<size_t>(-1);

        // Constant empty string rep storage pointer (_Rep at 0x00B3EB04, data at 0x00B3EB10)
        static constexpr u32 EMPTY_REP_DATA = 0x00B3EB10;

        // Construct from raw pointer (internal/convenience)
        explicit string(u32 id) : data(reinterpret_cast<char*>(id)) {}

        static string newEmpty() {
            return string(EMPTY_REP_DATA);
        }

        // Default constructor: Initializes as empty string
        // 0x002ff220 is THUMB (0x002ff220 | 1) - gstd_string_init
        string() {
            reinterpret_cast<char**(*)(char**, const char*)>(0x002ff220 | 1)(&data, "");
        }

        // C-string constructor: copies null-terminated C string
        // 0x002ff220 is THUMB (0x002ff220 | 1) - gstd_string_init
        string(const char* str) {
            reinterpret_cast<char**(*)(char**, const char*)>(0x002ff220 | 1)(&data, str ? str : "");
        }

        // Sized C-string constructor: copies n characters from str
        // 0x00104b60 is THUMB (0x00104b60 | 1) - StdString_assignRange
        string(const char* str, size_t n) {
            reinterpret_cast<string*(*)(string*, const char*, size_t)>(0x00104b60 | 1)(this, str, n);
        }

        // Copy constructor: increments reference count (COW) or deep copies if unshareable
        // 0x002ff260 is THUMB (0x002ff260 | 1) - gstd_string_copyCtor
        string(const string& other) {
            reinterpret_cast<string*(*)(string*, const string*)>(0x002ff260 | 1)(this, &other);
        }

        // Move constructor (C++11)
        string(string&& other) noexcept : data(other.data) {
            other.data = reinterpret_cast<char*>(EMPTY_REP_DATA);
        }

        // std::string conversion constructor
        string(const std::string& str) {
            reinterpret_cast<string*(*)(string*, const char*, size_t)>(0x00104b60 | 1)(this, str.data(), str.length());
        }

        // Destructor: decrements reference count and deallocates buffer when refcount reaches 0
        // 0x002febbc is THUMB (0x002febbc | 1) - gstd_string_dtor
        ~string() {
            reinterpret_cast<void(*)(char**)>(0x002febbc | 1)(&data);
        }

        // Copy assignment: increments rhs refcount, decrements/releases this, copies pointer
        // 0x002fffd8 is THUMB (0x002fffd8 | 1) - gstd_string_assign
        string& operator=(const string& rhs) {
            reinterpret_cast<string*(*)(string*, const string*)>(0x002fffd8 | 1)(this, &rhs);
            return *this;
        }

        // C-string assignment: replaces content with str (handles empty string via reset)
        // 0x00100aa0 is THUMB (0x00100aa0 | 1) - _ZNSsaSEPKc (std::string::operator=(const char*))
        string& operator=(const char* str) {
            reinterpret_cast<string*(*)(string*, const char*)>(0x00100aa0 | 1)(this, str ? str : "");
            return *this;
        }

        // Move assignment (C++11)
        string& operator=(string&& other) noexcept {
            if (this != &other) {
                this->~string();
                data = other.data;
                other.data = reinterpret_cast<char*>(EMPTY_REP_DATA);
            }
            return *this;
        }

        // std::string assignment
        string& operator=(const std::string& str) {
            return assign(str.data(), str.length());
        }

        // Assign methods (reusing assignment operators)
        string& assign(const string& str) {
            return *this = str;
        }

        string& assign(const char* str) {
            return *this = str;
        }

        string& assign(const char* str, size_t n) {
            return replace(0, length(), str, n);
        }

        string& assign(const std::string& str) {
            return assign(str.data(), str.length());
        }

        // set: Replaces string content using official assignment method
        void set(const char* str) {
            *this = str;
        }

        void set(const std::string& str) {
            *this = str;
        }

        // Raw buffer accessors
        const char* c_str() const {
            return data;
        }

        const char* data_ptr() const {
            return data;
        }

        // Size / capacity metrics (stored before data pointer in GNU libstdc++ _Rep)
        uint32_t length() const {
            return *reinterpret_cast<const uint32_t*>(data - 4);
        }

        uint32_t size() const {
            return length();
        }

        uint32_t capacity() const {
            return *reinterpret_cast<const uint32_t*>(data - 8);
        }

        int32_t refcount() const {
            return *reinterpret_cast<const int32_t*>(data - 12);
        }

        bool empty() const {
            return length() == 0;
        }

        // Clear: resets string to empty
        void clear() {
            *this = "";
        }

        // Reserve capacity: preallocates buffer
        // 0x001003e0 is THUMB (0x001003e0 | 1) - gstd_string_reserve
        void reserve(size_t res = 0) {
            reinterpret_cast<void(*)(string*, size_t)>(0x001003e0 | 1)(this, res);
        }

        // Resize: truncates or expands string
        // 0x008b9664 is ARM (0x008b9664) - String_resize
        void resize(size_t n) {
            reinterpret_cast<void(*)(string*, size_t)>(0x008b9664)(this, n);
        }

        // Append string: appends content of other to *this
        // 0x0011839c is ARM (0x0011839c) - gstd_string_append
        string& append(const string& other) {
            reinterpret_cast<string*(*)(string*, const string*)>(0x0011839c)(this, &other);
            return *this;
        }

        string& append(const char* str) {
            if (!str) return *this;
            string tmp(str);
            return append(tmp);
        }

        string& append(const char* str, size_t n) {
            if (!str || n == 0) return *this;
            string tmp(str, n);
            return append(tmp);
        }

        string& append(const std::string& str) {
            return append(str.data(), str.length());
        }

        void push_back(char c) {
            char buf[2] = {c, '\0'};
            append(buf, 1);
        }

        // Operator +=
        string& operator+=(const string& rhs) {
            return append(rhs);
        }

        string& operator+=(const char* rhs) {
            return append(rhs);
        }

        string& operator+=(const std::string& rhs) {
            return append(rhs);
        }

        string& operator+=(char rhs) {
            push_back(rhs);
            return *this;
        }

        // Replace range: replaces [pos, pos + n1) with s[0..n2)
        // 0x002ff534 is THUMB (0x002ff534 | 1)
        string& replace(size_t pos, size_t n1, const char* s, size_t n2) {
            reinterpret_cast<string*(*)(string*, size_t, size_t, const char*, size_t)>(0x002ff534 | 1)(this, pos, n1, s, n2);
            return *this;
        }

        string& replace(size_t pos, size_t n1, const string& str) {
            return replace(pos, n1, str.data, str.length());
        }

        string& replace(size_t pos, size_t n1, const char* s) {
            return replace(pos, n1, s, s ? strlen(s) : 0);
        }

        // Insert
        string& insert(size_t pos, const char* s, size_t n) {
            return replace(pos, 0, s, n);
        }

        string& insert(size_t pos, const string& str) {
            return replace(pos, 0, str.data, str.length());
        }

        string& insert(size_t pos, const char* s) {
            return replace(pos, 0, s, s ? strlen(s) : 0);
        }

        // Erase
        string& erase(size_t pos = 0, size_t count = npos) {
            uint32_t len = length();
            if (pos > len) return *this;
            if (count > len - pos) count = len - pos;
            return replace(pos, count, "", 0);
        }

        // Mutable subscript: unshares COW buffer (_M_leak) and returns reference to character
        // 0x008b9ad0 is ARM (0x008b9ad0) - String_cstr
        char& operator[](size_t pos) {
            return *reinterpret_cast<char*(*)(string*, size_t)>(0x008b9ad0)(this, pos);
        }

        // Const subscript
        char operator[](size_t pos) const {
            return data[pos];
        }

        char& at(size_t pos) {
            return (*this)[pos];
        }

        char at(size_t pos) const {
            return (*this)[pos];
        }

        char& front() { return (*this)[0]; }
        char front() const { return (*this)[0]; }
        char& back() { return (*this)[length() ? length() - 1 : 0]; }
        char back() const { return (*this)[length() ? length() - 1 : 0]; }

        // Comparison: Equality with C-string
        // 0x00125b4c is ARM (0x00125b4c) - gstd_string_equals
        bool operator==(const char* rhs) const {
            if (!rhs) return false;
            return reinterpret_cast<bool(*)(const string*, const char*)>(0x00125b4c)(this, rhs);
        }

        bool operator!=(const char* rhs) const {
            return !(*this == rhs);
        }

        // Comparison: Equality with string
        // 0x00917898 is ARM (0x00917898) - GstdString_equalExactLength
        bool operator==(const string& rhs) const {
            return reinterpret_cast<bool(*)(const string*, const string*)>(0x00917898)(this, &rhs);
        }

        bool operator!=(const string& rhs) const {
            return !(*this == rhs);
        }

        // Comparison: Lexicographical compare
        // 0x00137850 is ARM (0x00137850) - gstd_string_compare
        int compare(const string& rhs) const {
            return reinterpret_cast<int(*)(const string*, const string*)>(0x00137850)(this, &rhs);
        }

        bool operator<(const string& rhs) const {
            return compare(rhs) < 0;
        }

        bool operator<=(const string& rhs) const {
            return compare(rhs) <= 0;
        }

        bool operator>(const string& rhs) const {
            return compare(rhs) > 0;
        }

        bool operator>=(const string& rhs) const {
            return compare(rhs) >= 0;
        }

        // Search: contains character
        // 0x005818b8 is ARM (0x005818b8) - Util_stringContains
        bool contains(char c) const {
            return reinterpret_cast<bool(*)(const string*, char)>(0x005818b8)(this, c);
        }

        size_t find(char c, size_t pos = 0) const {
            if (pos >= length()) return npos;
            const char* p = reinterpret_cast<const char*>(memchr(data + pos, c, length() - pos));
            return p ? static_cast<size_t>(p - data) : npos;
        }

        size_t find(const char* s, size_t pos = 0) const {
            if (!s || pos > length()) return npos;
            if (*s == '\0') return pos;
            const char* p = strstr(data + pos, s);
            return p ? static_cast<size_t>(p - data) : npos;
        }

        size_t find(const string& s, size_t pos = 0) const {
            return find(s.c_str(), pos);
        }

        bool contains(const char* s) const {
            return find(s) != npos;
        }

        bool contains(const string& s) const {
            return find(s) != npos;
        }

        string substr(size_t pos = 0, size_t count = npos) const {
            uint32_t len = length();
            if (pos > len) return newEmpty();
            if (count > len - pos) count = len - pos;
            return string(data + pos, count);
        }

        bool starts_with(const char* prefix) const {
            if (!prefix) return false;
            size_t plen = strlen(prefix);
            return length() >= plen && memcmp(data, prefix, plen) == 0;
        }

        bool starts_with(const string& prefix) const {
            return length() >= prefix.length() && memcmp(data, prefix.data, prefix.length()) == 0;
        }

        bool ends_with(const char* suffix) const {
            if (!suffix) return false;
            size_t slen = strlen(suffix);
            return length() >= slen && memcmp(data + length() - slen, suffix, slen) == 0;
        }

        bool ends_with(const string& suffix) const {
            return length() >= suffix.length() && memcmp(data + length() - suffix.length(), suffix.data, suffix.length()) == 0;
        }

        void swap(string& other) noexcept {
            char* tmp = data;
            data = other.data;
            other.data = tmp;
        }

        // Iterators
        char* begin() { return data; }
        const char* begin() const { return data; }
        char* end() { return data + length(); }
        const char* end() const { return data + length(); }

        // std::string interoperability
        std::string to_std() const {
            return std::string(data, length());
        }

        operator std::string() const {
            return to_std();
        }

        bool operator==(const std::string& rhs) const {
            return length() == rhs.length() && memcmp(data, rhs.data(), length()) == 0;
        }

        bool operator!=(const std::string& rhs) const {
            return !(*this == rhs);
        }

        // Case transformation (game utilities)
        // 0x005822b0 is ARM (0x005822b0) - String_toLowerCopy
        static void toLower(gstd::string& out, const gstd::string& in) {
            reinterpret_cast<void(*)(gstd::string&, const gstd::string&)>(0x005822b0)(out, in);
        }

        static gstd::string toLower(const gstd::string& in) {
            return reinterpret_cast<gstd::string(*)(const gstd::string&)>(0x005822b0)(in);
        }

        // 0x00582310 is ARM (0x00582310) - String_toUpperCopy
        static void toUpper(gstd::string& out, const gstd::string& in) {
            reinterpret_cast<void(*)(gstd::string&, const gstd::string&)>(0x00582310)(out, in);
        }

        static gstd::string toUpper(const gstd::string& in) {
            return reinterpret_cast<gstd::string(*)(const gstd::string&)>(0x00582310)(in);
        }

        // Concatenation operators
        // 0x00121538 is ARM (0x00121538) - gstd_string_operatorPlusString
        friend string operator+(const string& lhs, const string& rhs) {
            return reinterpret_cast<string(*)(const string*, const string*)>(0x00121538)(&lhs, &rhs);
        }

        // 0x0010f154 is ARM (0x0010f154) - gstd_string_operatorPlusCString
        friend string operator+(const string& lhs, const char* rhs) {
            return reinterpret_cast<string(*)(const string*, const char*)>(0x0010f154)(&lhs, rhs);
        }

        // 0x00917b28 is ARM (0x00917b28) - gstd_string_concat (cstr + string)
        friend string operator+(const char* lhs, const string& rhs) {
            return reinterpret_cast<string(*)(const char*, const string*)>(0x00917b28)(lhs, &rhs);
        }

        // 0x00917c0c is ARM (0x00917c0c) - gstd_string_appendChar (string + char)
        friend string operator+(const string& lhs, char rhs) {
            return reinterpret_cast<string(*)(const string*, char)>(0x00917c0c)(&lhs, rhs);
        }

        friend void swap(string& a, string& b) noexcept {
            a.swap(b);
        }
    };

    inline gstd::string format(const char* fmt, ...) {
        char buffer[0x100] = {0};
        va_list argList;
        va_start(argList, fmt);
        gstd::vsnprintf(buffer, sizeof(buffer), fmt, argList);
        va_end(argList);
        return gstd::string(buffer);
    }
}
