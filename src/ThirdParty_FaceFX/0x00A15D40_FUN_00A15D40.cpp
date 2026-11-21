#include <new>
#include <string.h>

namespace OC3Ent { namespace Face {
void* FxAlloc(unsigned);
void FxFree(void*, unsigned);

template<class T> struct FxArrayBase {
    T* data;
    unsigned capacity;
    unsigned size;

    __forceinline FxArrayBase(unsigned n) {
        if (n == 0) data = 0;
        else data = static_cast<T*>(FxAlloc(n * sizeof(T)));
        capacity = n;
        size = 0;
    }
};

template<> __forceinline FxArrayBase<char>::FxArrayBase(unsigned n) {
    char* p;
    if (n == 0) p = 0;
    else p = static_cast<char*>(FxAlloc(n));
    data = p;
    capacity = n;
    size = 0;
}

struct FxString : FxArrayBase<char> {
    __forceinline FxString(const FxString& other)
        : FxArrayBase<char>(other.size == 0 ? 0 : other.size + 1) {
        unsigned length = other.size;
        const char* source = other.data;
        memcpy(data, source, length);
        size = other.size;
        if (size) data[size] = 0;
    }
    ~FxString();
};

struct Entry {
    FxString key;
    unsigned value;
    __forceinline Entry(const Entry& e) : key(e.key), value(e.value) {}
};

void FUN_00A09100(void*, const Entry*);
void FUN_00A1AB10(Entry*, Entry*);

template<class T> struct FxArray : FxArrayBase<T> {
    __forceinline FxArray(unsigned n) : FxArrayBase<T>(n) {}
    ~FxArray() {
        FUN_00A1AB10(data, data + size);
        FxFree(data, capacity * sizeof(T));
    }
    void FUN_00A15D40(const T&);
};

template<class T> __forceinline void Copy(void* dst, const T& src) {
    new (dst) T(src);
}

// Appends a string and its value to a hash bucket, growing the bucket when full.
// FUNCTION: 0x00A15D40
template<> void FxArray<Entry>::FUN_00A15D40(const Entry& entry) {
    if (size >= capacity) {
        unsigned cap = capacity == 0 ? 1 : capacity * 2;
        FxArray tmp(cap);
        while (tmp.size < size) {
            Copy(tmp.data + tmp.size, data[tmp.size]);
            ++tmp.size;
        }
        FUN_00A09100(tmp.data + tmp.size, &entry);
        ++tmp.size;
        Entry* oldData = data;
        data = tmp.data;
        tmp.data = oldData;
        unsigned oldCapacity = capacity;
        capacity = tmp.capacity;
        tmp.capacity = oldCapacity;
        unsigned oldSize = size;
        size = tmp.size;
        tmp.size = oldSize;
    } else {
        FUN_00A09100(data + size, &entry);
        ++size;
    }
}
}}

