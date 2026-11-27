#pragma once
#include <string.h>
struct FxTicker;
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
void __cdecl FxFree(void*, unsigned int);
void __cdecl FxFree(void*, int);
template<class T> __forceinline void FxSwap(T& a, T& b) { T t = a; a = b; b = t; }
template<class T> struct FxArrayBase {
    T* data;
    unsigned int size;
    unsigned int length;
    FxArrayBase() : data(0), size(0), length(0) {}
    struct EmptyString {};
    __forceinline FxArrayBase(EmptyString) : data(0), size(0) {
        if (size) FxFree(data, size);
        length = 0;
    }
    __forceinline FxArrayBase(unsigned int n) { T* p; if (!n) p = 0; else p = static_cast<T*>(FxAlloc(n * sizeof(T))); data = p; size = n; length = 0; }
    __forceinline FxArrayBase(unsigned int n, bool terminated) {
        T* p;
        if (!n) p = 0;
        else {
            if (terminated) ++n;
            if (!n) p = 0;
            else p = static_cast<T*>(FxAlloc(n * sizeof(T)));
        }
        data = p;
        size = n;
        length = 0;
    }
    __forceinline ~FxArrayBase() { FxFree(data, size); data = 0; length = 0; size = 0; }
    __forceinline void Swap(FxArrayBase& other) { FxSwap(data, other.data); FxSwap(size, other.size); FxSwap(length, other.length); }
};
class FxWString {
public:
    wchar_t* data;
    int unk4;
    FxWString(const char* ansi);
    ~FxWString();
    __forceinline const wchar_t* GetData() const { return data; }
};
class FxString {
public:
    FxArrayBase<char> buf;
    __forceinline FxString() : buf(FxArrayBase<char>::EmptyString()) {}
    __forceinline const char* c_str() {
        if (!buf.data) {
            char* buffer = static_cast<char*>(FxAlloc(16));
            char* oldBuffer = buf.data;
            buf.data = buffer;
            unsigned oldCapacity = buf.size;
            buf.size = 16;
            memset(&buf.length, 0, sizeof(buf.length));
            FxFree(oldBuffer, oldCapacity);
        }
        buf.data[buf.length] = 0;
        return buf.data;
    }
    __forceinline const char* GetData() { return c_str(); }
    __declspec(noalias) FxTicker* FUN_00A08E60(FxTicker*);
    FxString& FUN_00A08C90(const FxString& source);  // 0x00A08C90
    FxString* FUN_00A08CF0(const FxString&);  // 0x00A08CF0
    FxString(unsigned int reserve);
#ifdef DAO_FX_STRING_LOCAL_COPY_CONSTRUCTOR
    __forceinline FxString(const FxString& other);
#else
    __forceinline FxString(const FxString& other)
        : buf(other.buf.length == 0 ? 0 : other.buf.length + 1) {
        buf.length = Copy(buf.data, other.buf.data, other.buf.length, other);
        if (buf.length)
            buf.data[buf.length] = 0;
    }
#endif
    static __forceinline unsigned Copy(char* dst, const char* src, unsigned n, const FxString& other) {
        memcpy(dst, src, n);
        return other.buf.length;
    }
    FxString(const char* __restrict str, unsigned int len);
    // Value returns and temporary layouts are proven by 0x0084D4F0.
    FxString Substring(unsigned int pos, unsigned int count);
    FxWString ToWide();
};
} }
