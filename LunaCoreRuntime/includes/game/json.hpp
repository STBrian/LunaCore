#pragma once

#include "game/types.h"
#include "game/asserts.h"
#include "game/gstd/gstd_string.hpp"
#include "game/gstd/gstd_vector.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

namespace Json {

    using ArrayIndex = unsigned int;

    enum ValueType : u8 {
        nullValue = 0,
        intValue = 1,
        uintValue = 2,
        realValue = 3,
        stringValue = 4,
        booleanValue = 5,
        arrayValue = 6,
        objectValue = 7
    };

    enum CommentPlacement : u32 {
        commentBefore = 0,
        commentAfterOnSameLine = 1,
        commentAfter = 2,
        numberOfCommentPlacement = 3
    };

    class Value;
    class ValueIterator;
    class ValueConstIterator;

    // ------------------------------------------------------------------------
    // ValueIteratorBase / ValueIterator / ValueConstIterator (sizeof == 8)
    // ------------------------------------------------------------------------
    class ValueIteratorBase {
    public:
        void* current_ = nullptr; // +0x00 (RB-tree node in std::map<CZString, Value>)
        bool isNull_ = true;      // +0x04

        ValueIteratorBase() = default;

        // 0x0057ad54 is ARM - ValueIteratorBase::increment()
        void increment() {
            if (!isNull_) {
                reinterpret_cast<void(*)(ValueIteratorBase*)>(0x0057ad54)(this);
            }
        }

        // 0x0071c2a0 is ARM - ValueIteratorBase::isEqual(const ValueIteratorBase&) const
        bool isEqual(const ValueIteratorBase& other) const {
            return reinterpret_cast<bool(*)(const ValueIteratorBase*, const ValueIteratorBase*)>(0x0071c2a0)(this, &other);
        }

        // 0x0071c16c is ARM - ValueIteratorBase::memberName() const
        const char* memberName() const {
            return reinterpret_cast<const char*(*)(const ValueIteratorBase*)>(0x0071c16c)(this);
        }

        // 0x0071c294 is ARM - ValueIteratorBase::deref() const
        Value& deref() const {
            return *reinterpret_cast<Value*(*)(const ValueIteratorBase*)>(0x0071c294)(this);
        }

        // 0x0071c184 is ARM - ValueIteratorBase::key() const (defined after Value)
        inline Value key() const;

        bool operator==(const ValueIteratorBase& other) const {
            return isEqual(other);
        }

        bool operator!=(const ValueIteratorBase& other) const {
            return !isEqual(other);
        }
    };
    ASSERT_SIZE(ValueIteratorBase, 8);

    class ValueIterator : public ValueIteratorBase {
    public:
        ValueIterator() = default;

        Value& operator*() const {
            return deref();
        }

        Value* operator->() const {
            return &deref();
        }

        ValueIterator& operator++() {
            increment();
            return *this;
        }

        ValueIterator operator++(int) {
            ValueIterator tmp(*this);
            increment();
            return tmp;
        }
    };
    ASSERT_SIZE(ValueIterator, 8);

    class ValueConstIterator : public ValueIteratorBase {
    public:
        ValueConstIterator() = default;
        ValueConstIterator(const ValueIterator& other) : ValueIteratorBase(other) {}

        const Value& operator*() const {
            return deref();
        }

        const Value* operator->() const {
            return &deref();
        }

        ValueConstIterator& operator++() {
            increment();
            return *this;
        }

        ValueConstIterator operator++(int) {
            ValueConstIterator tmp(*this);
            increment();
            return tmp;
        }
    };
    ASSERT_SIZE(ValueConstIterator, 8);

    // ------------------------------------------------------------------------
    // Json::Value (sizeof == 16, alignof == 8)
    // ------------------------------------------------------------------------
    class Value {
    public:
        union ValueHolder {
            s64 int_;
            u64 uint_;
            double real_;
            bool bool_;
            char* string_;
            void* map_;
        };

        ValueHolder value_;       // +0x00 (8 bytes)
        u32 type_ : 8;            // +0x08 bits 0..7 (ValueType)
        u32 allocated_ : 1;       // +0x08 bit 8 (1 if string_ is heap-allocated)
        u32 reserved_ : 23;       // +0x08 bits 9..31
        void* comments_;          // +0x0c (CommentInfo[3]* or nullptr)

        // Static canonical null value in game memory (0x00b2ae50)
        static inline const Value& null = *reinterpret_cast<const Value*>(0x00b2ae50);

        // --------------------------------------------------------------------
        // Constructors & Destructor
        // --------------------------------------------------------------------

        // 0x0057c000 is ARM - Json::Value::Value(ValueType)
        Value(ValueType type = nullValue) {
            value_.uint_ = 0;
            reinterpret_cast<Value*(*)(Value*, ValueType)>(0x0057c000)(this, type);
        }

        // 0x0057c53c is ARM - Json::Value::Value(int)
        Value(int value) {
            reinterpret_cast<Value*(*)(Value*, int)>(0x0057c53c)(this, value);
        }

        Value(s32 value) : Value(static_cast<int>(value)) {}

        // 0x0057c558 is ARM - Json::Value::Value(unsigned int)
        Value(unsigned int value) {
            reinterpret_cast<Value*(*)(Value*, unsigned int)>(0x0057c558)(this, value);
        }

        Value(u32 value) : Value(static_cast<unsigned int>(value)) {}

        // 0x0057c570 is ARM - Json::Value::Value(Int64)
        Value(s64 value) {
            reinterpret_cast<Value*(*)(Value*, s64)>(0x0057c570)(this, value);
        }

        // 0x0057c588 is ARM - Json::Value::Value(UInt64)
        Value(u64 value) {
            reinterpret_cast<Value*(*)(Value*, u64)>(0x0057c588)(this, value);
        }

        // 0x0057c51c is ARM - Json::Value::Value(double) (hardfp d0)
        Value(double value) {
            reinterpret_cast<Value*(*)(Value*, double)>(0x0057c51c)(this, value);
        }

        Value(float value) : Value(static_cast<double>(value)) {}

        // 0x0057c0bc is ARM - Json::Value::Value(const char*)
        Value(const char* value) {
            reinterpret_cast<Value*(*)(Value*, const char*)>(0x0057c0bc)(this, value ? value : "");
        }

        // 0x0057c49c is ARM - Json::Value::Value(const gstd::string&)
        Value(const gstd::string& value) {
            reinterpret_cast<Value*(*)(Value*, const gstd::string*)>(0x0057c49c)(this, &value);
        }

        Value(const std::string& value) : Value(value.c_str()) {}

        // 0x0057c504 is ARM - Json::Value::Value(bool)
        Value(bool value) {
            reinterpret_cast<Value*(*)(Value*, bool)>(0x0057c504)(this, value);
        }

        // 0x0057c250 is ARM - Json::Value::Value(const Value&)
        Value(const Value& other) {
            reinterpret_cast<Value*(*)(Value*, const Value*)>(0x0057c250)(this, &other);
        }

        // Move constructor
        Value(Value&& other) noexcept
            : value_(other.value_),
              type_(other.type_),
              allocated_(other.allocated_),
              reserved_(other.reserved_),
              comments_(other.comments_) {
            other.value_.uint_ = 0;
            other.type_ = nullValue;
            other.allocated_ = 0;
            other.reserved_ = 0;
            other.comments_ = nullptr;
        }

        // 0x0057c5a0 is ARM - Json::Value::~Value()
        ~Value() {
            reinterpret_cast<Value*(*)(Value*)>(0x0057c5a0)(this);
        }

        // --------------------------------------------------------------------
        // Assignment & Swap
        // --------------------------------------------------------------------

        // 0x0057c6d4 is ARM - Json::Value::operator=(const Value&)
        Value& operator=(const Value& other) {
            return *reinterpret_cast<Value*(*)(Value*, const Value*)>(0x0057c6d4)(this, &other);
        }

        Value& operator=(Value&& other) noexcept {
            if (this != &other) {
                reinterpret_cast<Value*(*)(Value*)>(0x0057c5a0)(this);
                value_ = other.value_;
                type_ = other.type_;
                allocated_ = other.allocated_;
                reserved_ = other.reserved_;
                comments_ = other.comments_;
                other.value_.uint_ = 0;
                other.type_ = nullValue;
                other.allocated_ = 0;
                other.reserved_ = 0;
                other.comments_ = nullptr;
            }
            return *this;
        }

        void swap(Value& other) noexcept {
            ValueHolder tmpVal = value_;
            u32 tmpType = type_;
            u32 tmpAlloc = allocated_;
            u32 tmpRes = reserved_;
            void* tmpComments = comments_;

            value_ = other.value_;
            type_ = other.type_;
            allocated_ = other.allocated_;
            reserved_ = other.reserved_;
            comments_ = other.comments_;

            other.value_ = tmpVal;
            other.type_ = tmpType;
            other.allocated_ = tmpAlloc;
            other.reserved_ = tmpRes;
            other.comments_ = tmpComments;
        }

        // --------------------------------------------------------------------
        // Type Queries
        // --------------------------------------------------------------------

        ValueType type() const {
            return static_cast<ValueType>(type_);
        }

        // 0x0071cddc is ARM - Json::Value::isNull() const
        bool isNull() const {
            return reinterpret_cast<bool(*)(const Value*)>(0x0071cddc)(this);
        }

        // 0x0071cdc8 is ARM - Json::Value::isBool() const
        bool isBool() const {
            return reinterpret_cast<bool(*)(const Value*)>(0x0071cdc8)(this);
        }

        // 0x0071cc30 is ARM - Json::Value::isInt() const
        bool isInt() const {
            return reinterpret_cast<bool(*)(const Value*)>(0x0071cc30)(this);
        }

        // 0x0071cdf0 is ARM - Json::Value::isUInt() const
        bool isUInt() const {
            return reinterpret_cast<bool(*)(const Value*)>(0x0071cdf0)(this);
        }

        // 0x0071c318 is ARM - Json::Value::isIntegral() const (validated: excludes bool)
        bool isIntegral() const {
            return !isBool() && reinterpret_cast<bool(*)(const Value*)>(0x0071c318)(this);
        }

        // 0x0071d054 is ARM - Json::Value::isDouble() const
        bool isDouble() const {
            return reinterpret_cast<bool(*)(const Value*)>(0x0071d054)(this);
        }

        bool isNumeric() const {
            return isIntegral() || isDouble();
        }

        // 0x0071d0c4 is ARM - Json::Value::isString() const
        bool isString() const {
            return reinterpret_cast<bool(*)(const Value*)>(0x0071d0c4)(this);
        }

        // 0x0071cf0c is ARM - Json::Value::isArray() const (validated: excludes nullValue)
        bool isArray() const {
            return !isNull() && reinterpret_cast<bool(*)(const Value*)>(0x0071cf0c)(this);
        }

        bool isArrayOrNull() const {
            return reinterpret_cast<bool(*)(const Value*)>(0x0071cf0c)(this);
        }

        // 0x0071d0ac is ARM - Json::Value::isObject() const (validated: excludes nullValue)
        bool isObject() const {
            return !isNull() && reinterpret_cast<bool(*)(const Value*)>(0x0071d0ac)(this);
        }

        bool isObjectOrNull() const {
            return reinterpret_cast<bool(*)(const Value*)>(0x0071d0ac)(this);
        }

        // --------------------------------------------------------------------
        // Value Extraction
        // --------------------------------------------------------------------

        // 0x0071d0d8 is ARM - Json::Value::asCString() const (validated: returns defaultValue if not string)
        const char* asCString(const char* defaultValue = "") const {
            if (!isString()) return defaultValue;
            const char* res = reinterpret_cast<const char*(*)(const Value*)>(0x0071d0d8)(this);
            return res ? res : defaultValue;
        }

        // 0x0071cfc0 is ARM - Json::Value::asString(const gstd::string& defaultValue) const
        gstd::string asString(const gstd::string& defaultValue = gstd::string::newEmpty()) const {
            if (!isString() && !isBool() && !isNull()) return defaultValue;
            return reinterpret_cast<gstd::string(*)(const Value*, const gstd::string*)>(0x0071cfc0)(this, &defaultValue);
        }

        gstd::string asString(const char* defaultValue) const {
            gstd::string def(defaultValue ? defaultValue : "");
            return asString(def);
        }

        gstd::string asString(const std::string& defaultValue) const {
            gstd::string def(defaultValue);
            return asString(def);
        }

        // 0x0071cb5c is ARM - Json::Value::asInt(int defaultValue) const
        int asInt(int defaultValue = 0) const {
            if (!isNumeric() && !isBool() && !isNull()) return defaultValue;
            return reinterpret_cast<int(*)(const Value*, int)>(0x0071cb5c)(this, defaultValue);
        }

        // 0x0071cd64 is ARM - Json::Value::asUInt(unsigned int defaultValue) const
        unsigned int asUInt(unsigned int defaultValue = 0) const {
            if (!isNumeric() && !isBool() && !isNull()) return defaultValue;
            return reinterpret_cast<unsigned int(*)(const Value*, unsigned int)>(0x0071cd64)(this, defaultValue);
        }

        // 0x0071c33c is ARM - Json::Value::asInt64() const
        s64 asInt64() const {
            if (!isNumeric() && !isBool() && !isNull()) return 0;
            return reinterpret_cast<s64(*)(const Value*)>(0x0071c33c)(this);
        }

        // 0x0071ce94 is ARM - Json::Value::asInt64(s64 defaultValue) const
        s64 asInt64(s64 defaultValue) const {
            if (!isNumeric() && !isBool() && !isNull()) return defaultValue;
            return reinterpret_cast<s64(*)(const Value*, s64)>(0x0071ce94)(this, defaultValue);
        }

        // 0x0071c3b0 is ARM - Json::Value::asUInt64() const
        u64 asUInt64(u64 defaultValue = 0) const {
            if (isNull() || (!isNumeric() && !isBool())) return defaultValue;
            return reinterpret_cast<u64(*)(const Value*)>(0x0071c3b0)(this);
        }

        // 0x0071ce04 is ARM - Json::Value::asFloat(float defaultValue) const (hardfp s0)
        float asFloat(float defaultValue = 0.0f) const {
            if (!isNumeric() && !isBool() && !isNull()) return defaultValue;
            return reinterpret_cast<float(*)(const Value*, float)>(0x0071ce04)(this, defaultValue);
        }

        // 0x0071cf28 is ARM - Json::Value::asDouble(double defaultValue) const (hardfp d0)
        double asDouble(double defaultValue = 0.0) const {
            if (!isNumeric() && !isBool() && !isNull()) return defaultValue;
            return reinterpret_cast<double(*)(const Value*, double)>(0x0071cf28)(this, defaultValue);
        }

        // 0x0071cc40 is ARM - Json::Value::asBool(bool defaultValue) const
        bool asBool(bool defaultValue = false) const {
            return reinterpret_cast<bool(*)(const Value*, bool)>(0x0071cc40)(this, defaultValue);
        }

        // 0x0071ccf8 is ARM - Minecraft extension: returns StringUtils::hashCode of string/bool or defaultValue
        u32 asStringHash(u32 defaultValue = 0) const {
            if (!isString() && !isBool() && !isNull()) return defaultValue;
            return reinterpret_cast<u32(*)(const Value*, const u32*)>(0x0071ccf8)(this, &defaultValue);
        }

        // --------------------------------------------------------------------
        // Size, Empty, Clear, Resize, Comparisons
        // --------------------------------------------------------------------

        // 0x0071ca7c is ARM - Json::Value::size() const
        ArrayIndex size() const {
            return reinterpret_cast<ArrayIndex(*)(const Value*)>(0x0071ca7c)(this);
        }

        // 0x0071cbfc is ARM - Json::Value::empty() const
        bool empty() const {
            return reinterpret_cast<bool(*)(const Value*)>(0x0071cbfc)(this);
        }

        bool operator!() const {
            return isNull();
        }

        explicit operator bool() const {
            return !isNull();
        }

        // 0x0057bd04 is ARM - Json::Value::resize(ArrayIndex newSize)
        void resize(ArrayIndex newSize) {
            if (!isArrayOrNull()) return;
            reinterpret_cast<void(*)(Value*, ArrayIndex)>(0x0057bd04)(this, newSize);
        }

        void clear() {
            if (type_ == arrayValue) {
                resize(0);
            } else if (type_ == objectValue) {
                *this = Value(objectValue);
            }
        }

        // 0x0071d11c is ARM - Json::Value::operator==(const Value&) const
        bool operator==(const Value& other) const {
            return reinterpret_cast<bool(*)(const Value*, const Value*)>(0x0071d11c)(this, &other);
        }

        bool operator!=(const Value& other) const {
            return !(*this == other);
        }

        // --------------------------------------------------------------------
        // Array Access & Mutation
        // --------------------------------------------------------------------

        // 0x0057c778 is ARM - Json::Value::operator[](ArrayIndex) (mutable; converts null to array)
        Value& operator[](ArrayIndex index) {
            return *reinterpret_cast<Value*(*)(Value*, ArrayIndex)>(0x0057c778)(this, index);
        }

        Value& operator[](u32 index) {
            return (*this)[static_cast<ArrayIndex>(index)];
        }

        // 0x0057c760 is ARM - Json::Value::operator[](int) (mutable; asserts index >= 0)
        Value& operator[](int index) {
            return *reinterpret_cast<Value*(*)(Value*, int)>(0x0057c760)(this, index);
        }

        Value& operator[](s32 index) {
            return (*this)[static_cast<int>(index)];
        }

        // 0x0071d4a0 is ARM - Json::Value::operator[](ArrayIndex) const (validated: returns null if not array)
        const Value& operator[](ArrayIndex index) const {
            if (!isArray()) return null;
            return *reinterpret_cast<const Value*(*)(const Value*, ArrayIndex)>(0x0071d4a0)(this, index);
        }

        const Value& operator[](u32 index) const {
            return (*this)[static_cast<ArrayIndex>(index)];
        }

        // 0x0071d488 is ARM - Json::Value::operator[](int) const (validated: returns null if index < 0 or not array)
        const Value& operator[](int index) const {
            if (index < 0 || !isArray()) return null;
            return *reinterpret_cast<const Value*(*)(const Value*, int)>(0x0071d488)(this, index);
        }

        const Value& operator[](s32 index) const {
            return (*this)[static_cast<int>(index)];
        }

        // Read-only array access (never mutates, even on non-const Value)
        const Value& at(ArrayIndex index) const {
            return (*this)[index];
        }

        const Value& at(u32 index) const {
            return (*this)[static_cast<ArrayIndex>(index)];
        }

        const Value& at(int index) const {
            return (*this)[index];
        }

        const Value& at(s32 index) const {
            return (*this)[static_cast<int>(index)];
        }

        bool isValidIndex(ArrayIndex index) const {
            return isArray() && index < size();
        }

        // 0x0057bcdc is ARM - Json::Value::append(const Value&)
        Value& append(const Value& value) {
            return *reinterpret_cast<Value*(*)(Value*, const Value*)>(0x0057bcdc)(this, &value);
        }

        // --------------------------------------------------------------------
        // Object Access & Mutation
        // --------------------------------------------------------------------

        // 0x0057ba8c is ARM - Json::Value::operator[](const char*) (mutable; converts null to object)
        Value& operator[](const char* key) {
            return *reinterpret_cast<Value*(*)(Value*, const char*)>(0x0057ba8c)(this, key ? key : "");
        }

        // 0x0057c754 is ARM - Json::Value::operator[](const gstd::string&) (mutable)
        Value& operator[](const gstd::string& key) {
            return *reinterpret_cast<Value*(*)(Value*, const gstd::string*)>(0x0057c754)(this, &key);
        }

        Value& operator[](const std::string& key) {
            return (*this)[key.c_str()];
        }

        // 0x0071d370 is ARM - Json::Value::operator[](const char*) const (validated: returns null if not object)
        const Value& operator[](const char* key) const {
            if (!isObject() || !key) return null;
            return *reinterpret_cast<const Value*(*)(const Value*, const char*)>(0x0071d370)(this, key);
        }

        // 0x0071d368 is ARM - Json::Value::operator[](const gstd::string&) const (validated: returns null if not object)
        const Value& operator[](const gstd::string& key) const {
            if (!isObject()) return null;
            return *reinterpret_cast<const Value*(*)(const Value*, const gstd::string*)>(0x0071d368)(this, &key);
        }

        const Value& operator[](const std::string& key) const {
            return (*this)[key.c_str()];
        }

        // Read-only object access (never mutates, even on non-const Value)
        const Value& at(const char* key) const {
            return (*this)[key];
        }

        const Value& at(const gstd::string& key) const {
            return (*this)[key];
        }

        const Value& at(const std::string& key) const {
            return (*this)[key.c_str()];
        }

        // 0x0071ca08 is ARM - Json::Value::get(const char*, const Value&) const
        Value get(const char* key, const Value& defaultValue) const {
            if (!isObject() || !key) return defaultValue;
            return reinterpret_cast<Value(*)(const Value*, const char*, const Value*)>(0x0071ca08)(this, key, &defaultValue);
        }

        // 0x0071ca44 is ARM - Json::Value::get(const gstd::string&, const Value&) const
        Value get(const gstd::string& key, const Value& defaultValue) const {
            if (!isObject()) return defaultValue;
            return reinterpret_cast<Value(*)(const Value*, const gstd::string*, const Value*)>(0x0071ca44)(this, &key, &defaultValue);
        }

        Value get(const std::string& key, const Value& defaultValue) const {
            return get(key.c_str(), defaultValue);
        }

        Value get(ArrayIndex index, const Value& defaultValue) const {
            const Value* value = &((*this)[index]);
            return value == &null ? defaultValue : *value;
        }

        // 0x0071d068 is ARM - Json::Value::isMember(const char*) const (validated: returns false if not object)
        bool isMember(const char* key) const {
            if (!isObject() || !key) return false;
            return reinterpret_cast<bool(*)(const Value*, const char*)>(0x0071d068)(this, key);
        }

        // 0x0071d088 is ARM - Json::Value::isMember(const gstd::string&) const (validated: returns false if not object)
        bool isMember(const gstd::string& key) const {
            if (!isObject()) return false;
            return reinterpret_cast<bool(*)(const Value*, const gstd::string*)>(0x0071d088)(this, &key);
        }

        bool isMember(const std::string& key) const {
            return isMember(key.c_str());
        }

        bool contains(const char* key) const {
            return isMember(key);
        }

        bool contains(const gstd::string& key) const {
            return isMember(key);
        }

        bool contains(const std::string& key) const {
            return isMember(key.c_str());
        }

        // 0x0057b918 is ARM - Json::Value::removeMember(const char*)
        Value removeMember(const char* key) {
            if (!isObject() || !key) return Value(nullValue);
            return reinterpret_cast<Value(*)(Value*, const char*)>(0x0057b918)(this, key);
        }

        // 0x0057b910 is ARM - Json::Value::removeMember(const gstd::string&)
        Value removeMember(const gstd::string& key) {
            if (!isObject()) return Value(nullValue);
            return reinterpret_cast<Value(*)(Value*, const gstd::string*)>(0x0057b910)(this, &key);
        }

        Value removeMember(const std::string& key) {
            return removeMember(key.c_str());
        }

        // 0x0071c428 is ARM - Json::Value::getMemberNames() const
        gstd::vector<gstd::string> getMemberNames() const {
            if (!isObject()) return gstd::vector<gstd::string>();
            return reinterpret_cast<gstd::vector<gstd::string>(*)(const Value*)>(0x0071c428)(this);
        }

        // --------------------------------------------------------------------
        // Comments
        // --------------------------------------------------------------------

        // 0x0057b834 is ARM - Json::Value::setComment(const gstd::string&, CommentPlacement)
        void setComment(const gstd::string& comment, CommentPlacement placement) {
            if (placement >= numberOfCommentPlacement) return;
            reinterpret_cast<void(*)(Value*, const gstd::string*, CommentPlacement)>(0x0057b834)(this, &comment, placement);
        }

        void setComment(const char* comment, CommentPlacement placement) {
            gstd::string str(comment ? comment : "");
            setComment(str, placement);
        }

        // 0x0071c2fc is ARM - Json::Value::hasComment(CommentPlacement) const
        bool hasComment(CommentPlacement placement) const {
            if (placement >= numberOfCommentPlacement) return false;
            return reinterpret_cast<bool(*)(const Value*, CommentPlacement)>(0x0071c2fc)(this, placement);
        }

        // 0x0071c2c8 is ARM - Json::Value::getComment(CommentPlacement) const
        gstd::string getComment(CommentPlacement placement) const {
            if (placement >= numberOfCommentPlacement) return gstd::string::newEmpty();
            return reinterpret_cast<gstd::string(*)(const Value*, CommentPlacement)>(0x0071c2c8)(this, placement);
        }

        // --------------------------------------------------------------------
        // Iterators (enables range-based for loops)
        // --------------------------------------------------------------------

        // 0x0057bca0 is ARM - Json::Value::begin()
        ValueIterator begin() {
            ValueIterator it;
            reinterpret_cast<void(*)(ValueIterator*, Value*)>(0x0057bca0)(&it, this);
            return it;
        }

        // 0x0057bc68 is ARM - Json::Value::end()
        ValueIterator end() {
            ValueIterator it;
            reinterpret_cast<void(*)(ValueIterator*, Value*)>(0x0057bc68)(&it, this);
            return it;
        }

        // 0x0071cbc0 is ARM - Json::Value::begin() const
        ValueConstIterator begin() const {
            ValueConstIterator it;
            reinterpret_cast<void(*)(ValueConstIterator*, const Value*)>(0x0071cbc0)(&it, this);
            return it;
        }

        // 0x0071c9d0 is ARM - Json::Value::end() const
        ValueConstIterator end() const {
            ValueConstIterator it;
            reinterpret_cast<void(*)(ValueConstIterator*, const Value*)>(0x0071c9d0)(&it, this);
            return it;
        }

        // --------------------------------------------------------------------
        // Serialization
        // --------------------------------------------------------------------

        // 0x0071c8f0 is ARM - Json::Value::toStyledString() const
        gstd::string toStyledString() const {
            return reinterpret_cast<gstd::string(*)(const Value*)>(0x0071c8f0)(this);
        }
    };
    ASSERT_SIZE(Value, 16);

    // 0x0071c184 is ARM - ValueIteratorBase::key() const
    inline Value ValueIteratorBase::key() const {
        return reinterpret_cast<Value(*)(const ValueIteratorBase*)>(0x0071c184)(this);
    }

    // ------------------------------------------------------------------------
    // Json::Features (sizeof == 2)
    // ------------------------------------------------------------------------
    struct Features {
        bool allowComments_ = true;  // +0x00
        bool strictRoot_ = false;    // +0x01

        static Features all() {
            return Features{true, false};
        }

        // 0x0057f364 is ARM - Json::Features::strictMode()
        static Features strictMode() {
            u16 raw = reinterpret_cast<u16(*)(void)>(0x0057f364)();
            Features f;
            f.allowComments_ = (raw & 0xFF) != 0;
            f.strictRoot_ = ((raw >> 8) & 0xFF) != 0;
            return f;
        }
    };
    ASSERT_SIZE(Features, 2);

    // ------------------------------------------------------------------------
    // Json::Reader (sizeof == 120, alignof == 4)
    // ------------------------------------------------------------------------
    class Reader {
    public:
        u8 nodes_[44];             // +0x00 (std::stack<Value*>, deque size 44)
        u8 errors_[44];            // +0x2c (std::deque<ErrorInfo>, size 44)
        gstd::string document_;    // +0x58
        const char* begin_;        // +0x5c
        const char* end_;          // +0x60
        const char* current_;      // +0x64
        const char* lastValueEnd_; // +0x68
        Value* lastValue_;         // +0x6c
        gstd::string commentsBefore_; // +0x70
        Features features_;        // +0x74 (2 bytes)
        bool collectComments_;     // +0x76
        u8 pad_;                   // +0x77

        // 0x0057f0e0 is ARM - Json::Reader::Reader()
        Reader()
            : document_(gstd::string::EMPTY_REP_DATA),
              commentsBefore_(gstd::string::EMPTY_REP_DATA) {
            reinterpret_cast<Reader*(*)(Reader*)>(0x0057f0e0)(this);
        }

        explicit Reader(const Features& features) : Reader() {
            features_ = features;
        }

        // 0x0057f1a0 is ARM - Json::Reader::~Reader()
        ~Reader() {
            reinterpret_cast<Reader*(*)(Reader*)>(0x0057f1a0)(this);
            // Reset gstd::string handles so C++ member destructors don't double-free
            document_.data = reinterpret_cast<char*>(gstd::string::EMPTY_REP_DATA);
            commentsBefore_.data = reinterpret_cast<char*>(gstd::string::EMPTY_REP_DATA);
        }

        Reader(const Reader&) = delete;
        Reader& operator=(const Reader&) = delete;

        // 0x0057e370 is ARM - Json::Reader::parse(const gstd::string&, Value&, bool)
        bool parse(const gstd::string& document, Value& root, bool collectComments = true) {
            return reinterpret_cast<bool(*)(Reader*, const gstd::string*, Value*, bool)>(0x0057e370)(this, &document, &root, collectComments);
        }

        // 0x0057e080 is ARM - Json::Reader::parse(const char*, const char*, Value&, bool)
        bool parse(const char* beginDoc, const char* endDoc, Value& root, bool collectComments = true) {
            return reinterpret_cast<bool(*)(Reader*, const char*, const char*, Value*, bool)>(0x0057e080)(this, beginDoc, endDoc, &root, collectComments);
        }

        bool parse(const char* document, Value& root, bool collectComments = true) {
            if (!document) return false;
            return parse(document, document + strlen(document), root, collectComments);
        }

        bool parse(const std::string& document, Value& root, bool collectComments = true) {
            return parse(document.data(), document.data() + document.size(), root, collectComments);
        }

        // 0x0071d664 is ARM - Json::Reader::getFormattedErrorMessages() const
        gstd::string getFormattedErrorMessages() const {
            return reinterpret_cast<gstd::string(*)(const Reader*)>(0x0071d664)(this);
        }

        // 0x0071d5c0 is ARM - Json::Reader::getLocationLineAndColumn(Location) const
        gstd::string getLocationLineAndColumn(const char* location) const {
            return reinterpret_cast<gstd::string(*)(const Reader*, const char*)>(0x0071d5c0)(this, location);
        }
    };
    ASSERT_SIZE(Reader, 120);

    // ------------------------------------------------------------------------
    // Json::FastWriter (sizeof == 12, alignof == 4)
    // ------------------------------------------------------------------------
    class FastWriter {
    public:
        void* vtable_;                 // +0x00 (0x009d9f20)
        gstd::string document_;        // +0x04
        bool yamlCompatiblityEnabled_; // +0x08

        // 0x00579804 is ARM - Json::FastWriter::FastWriter()
        FastWriter() : document_(gstd::string::EMPTY_REP_DATA) {
            reinterpret_cast<FastWriter*(*)(FastWriter*)>(0x00579804)(this);
        }

        // Member destructor automatically destroys document_ via gstd::string::~string()
        ~FastWriter() = default;

        FastWriter(const FastWriter&) = delete;
        FastWriter& operator=(const FastWriter&) = delete;

        void enableYAMLCompatibility() {
            yamlCompatiblityEnabled_ = true;
        }

        // 0x00579784 is ARM - Json::FastWriter::write(const Value&)
        gstd::string write(const Value& root) {
            return reinterpret_cast<gstd::string(*)(FastWriter*, const Value*)>(0x00579784)(this, &root);
        }
    };
    ASSERT_SIZE(FastWriter, 12);

    // ------------------------------------------------------------------------
    // Json::StyledWriter (sizeof == 36, alignof == 4)
    // ------------------------------------------------------------------------
    class StyledWriter {
    public:
        void* vtable_;                          // +0x00 (0x009d9f34)
        gstd::vector<gstd::string> childValues_;// +0x04 (12 bytes)
        gstd::string document_;                 // +0x10 (4 bytes)
        gstd::string indentString_;             // +0x14 (4 bytes)
        int rightMargin_;                       // +0x18 (default 74)
        int indentSize_;                        // +0x1c (default 3)
        bool addChildValues_;                   // +0x20

        // 0x0057aab0 is ARM - Json::StyledWriter::StyledWriter()
        StyledWriter()
            : document_(gstd::string::EMPTY_REP_DATA),
              indentString_(gstd::string::EMPTY_REP_DATA),
              addChildValues_(false) {
            reinterpret_cast<StyledWriter*(*)(StyledWriter*)>(0x0057aab0)(this);
        }

        // Member destructors destroy indentString_, document_, childValues_ in reverse order
        ~StyledWriter() = default;

        StyledWriter(const StyledWriter&) = delete;
        StyledWriter& operator=(const StyledWriter&) = delete;

        // 0x0057a898 is ARM - Json::StyledWriter::write(const Value&)
        gstd::string write(const Value& root) {
            return reinterpret_cast<gstd::string(*)(StyledWriter*, const Value*)>(0x0057a898)(this, &root);
        }
    };
    ASSERT_SIZE(StyledWriter, 36);

    // ------------------------------------------------------------------------
    // Formatting Helper Functions
    // ------------------------------------------------------------------------

    // 0x0057ab14 is ARM - Json::valueToString(bool)
    inline gstd::string valueToString(bool value) {
        return reinterpret_cast<gstd::string(*)(bool)>(0x0057ab14)(value);
    }

    // 0x0057ab40 is ARM - Json::valueToString(double) (hardfp d0)
    inline gstd::string valueToString(double value) {
        return reinterpret_cast<gstd::string(*)(double)>(0x0057ab40)(value);
    }

    // 0x0057ac48 is ARM - Json::valueToString(Int64)
    inline gstd::string valueToString(s64 value) {
        return reinterpret_cast<gstd::string(*)(s64)>(0x0057ac48)(value);
    }

    // 0x0057ace4 is ARM - Json::valueToString(UInt64)
    inline gstd::string valueToString(u64 value) {
        return reinterpret_cast<gstd::string(*)(u64)>(0x0057ace4)(value);
    }

    // 0x0057adc8 is ARM - Json::valueToQuotedString(const char*)
    inline gstd::string valueToQuotedString(const char* value) {
        return reinterpret_cast<gstd::string(*)(const char*)>(0x0057adc8)(value ? value : "");
    }

} // namespace Json
