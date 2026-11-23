#pragma once

#include <string.h>
#include <wchar.h>
#pragma intrinsic(wcslen)
#include <windows.h>
#include <stdarg.h>
#ifdef DAO_ECSTRING_NATIVE_STL
#include "VC8StringOperations.h"
#else
#include <xstring>
namespace std {
template<> class basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >
#if !defined(DAO_ADOPT_AREA_LOAD_TYPES) && !defined(DAO_TOKEN_WSTRING_OPERATIONS) && !defined(DAO_CREDITS_WSTRING_OPERATIONS)
    : public _String_val<wchar_t, allocator<wchar_t> >
#endif
{
public:
    typedef __w64 unsigned size_type;
    typedef _String_iterator<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > iterator;
    typedef _String_const_iterator<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > const_iterator;
#if defined(DAO_CREDITS_WSTRING_OPERATIONS)
    unsigned allocatorStorage;
    unsigned buffer[4];
#elif defined(DAO_TOKEN_WSTRING_OPERATIONS) || defined(DAO_ADOPT_AREA_LOAD_TYPES)
    unsigned allocatorStorage;
#ifdef DAO_WSTRING_UNION_BUFFER
    union { wchar_t buffer[8]; wchar_t* heap; };
#else
    wchar_t buffer[8];
#endif
#elif defined(DAO_GFF_WSTRING_OPERATIONS)
    unsigned int buffer[4];
#elif defined(DAO_WSTRING_CONCAT_OPERATIONS)
    // The allocator occupies the first byte. Keep the buffer at +4 with its natural alignment.
    unsigned short storagePadding;
    wchar_t buffer[8];
#elif defined(DAO_EXTERNAL_WSTRING_OPERATIONS) && !defined(DAO_CONSOLE_WSTRING_OPERATIONS)
    // VC8 protects this inline buffer with /GS when the string operations are external.
    __declspec(align(4)) wchar_t buffer[8];
#else
    union { wchar_t buffer[8]; wchar_t* heap; };
#endif
    unsigned _Mysize;
    unsigned _Myres;
    __declspec(noinline) basic_string();
    explicit basic_string(const allocator<wchar_t>&) { _Tidy(); }
    void _Eos(unsigned n) { _Mysize = n; _Myptr()[n] = 0; }
    void _Tidy(bool built = false, unsigned newsize = 0) {
#if defined(DAO_ADOPT_AREA_LOAD_TYPES) || defined(DAO_TOKEN_WSTRING_OPERATIONS) || defined(DAO_CREDITS_WSTRING_OPERATIONS)
        if (built && _Myres >= 8) allocator<wchar_t>().deallocate(*(wchar_t**)buffer, _Myres + 1);
#else
        if (built && _Myres >= 8) _Alval.deallocate(*(wchar_t**)buffer, _Myres + 1);
#endif
        _Myres = 7;
        _Eos(newsize);
    }
    basic_string(const basic_string&);
#if defined(DAO_LIST_SWAP_TYPES) || defined(DAO_CONSOLE_WSTRING_OPERATIONS) || defined(DAO_TOKEN_WSTRING_OPERATIONS)
    basic_string& operator=(const basic_string&);
#endif
#if defined(DAO_WSTRING_CONCAT_OPERATIONS)
    basic_string(const char*);
    basic_string& operator=(const basic_string&);
    basic_string operator+(const wchar_t*) const;
    size_type find(wchar_t, size_type) const;
#elif defined(DAO_EXTERNAL_WSTRING_OPERATIONS)
    explicit basic_string(const char*);
#endif
#if defined(DAO_CONTENT_WSTRING_OPERATIONS) || defined(DAO_GFF_WSTRING_OPERATIONS) || defined(DAO_EXTERNAL_WSTRING_OPERATIONS)
    basic_string(const wchar_t*);
#else
    __forceinline basic_string(const wchar_t* s) {
        _Myres = 7; _Mysize = 0; buffer[0] = 0;
        assign(s, (unsigned)wcslen(s));
    }
#endif
#pragma intrinsic(wcslen)
    basic_string(const wchar_t*, unsigned);
#if defined(DAO_CONTENT_WSTRING_OPERATIONS) || defined(DAO_WSTRING_CONCAT_OPERATIONS) || defined(DAO_GFF_WSTRING_OPERATIONS) || defined(DAO_ADOPT_AREA_LOAD_TYPES) || defined(DAO_CONSOLE_WSTRING_OPERATIONS) || defined(DAO_TOKEN_WSTRING_OPERATIONS) || defined(DAO_CREDITS_WSTRING_OPERATIONS)
    ~basic_string();
#elif defined(DAO_EXTERNAL_WSTRING_OPERATIONS)
    ~basic_string() throw();
#else
    ~basic_string() throw() {
        if (_Myres >= 8) ::operator delete(*(void**)buffer);
        _Myres = 7; _Mysize = 0; buffer[0] = 0;
    }
#endif
    basic_string& assign(const wchar_t*, unsigned);
    basic_string& assign(const wchar_t*);
    basic_string& assign(const basic_string&);
    basic_string& assign(const basic_string&, unsigned, unsigned);
    template<class It> basic_string& assign(It first, It last) {
        return _Assign(first, last, _Iter_cat(first));
    }
    template<class It> basic_string& _Assign(It first, It last, input_iterator_tag);
    iterator begin() { return iterator(_Myptr(), (const _Container_base*)this); }
    iterator end() { return iterator(_Myptr() + _Mysize, (const _Container_base*)this); }
    basic_string& erase(unsigned = 0, unsigned = ~0u);
    basic_string& insert(unsigned, const wchar_t*, unsigned);
    basic_string& append(unsigned, wchar_t);
#ifdef DAO_TOKEN_WSTRING_OPERATIONS
    unsigned find(const basic_string&, unsigned);
    basic_string substr(unsigned, unsigned);
    void FUN_004C1ED0(unsigned);
    void append(const basic_string&);
#endif
#ifdef DAO_LIST_SWAP_TYPES
    unsigned find(wchar_t, unsigned) const;
#endif
    unsigned find(const basic_string&, unsigned) const;
    basic_string& replace(unsigned, unsigned, const basic_string&);
    int compare(unsigned, unsigned, const wchar_t*, unsigned) const;
    basic_string substr(unsigned, unsigned) const;
    // The checked substring used by Trim and Split returns through a hidden output pointer.
    basic_string substr(int offset, int count);
    unsigned size() const { return _Mysize; }
    unsigned length() const { return _Mysize; }
#ifdef DAO_CONSOLE_WSTRING_OPERATIONS
    const wchar_t* c_str() const { const wchar_t* p; if (_Myres >= 8) p = *(const wchar_t* const*)buffer; else p = buffer; _ReadWriteBarrier(); return p; }
    wchar_t at(unsigned i) const { unsigned n = _Mysize; _ReadWriteBarrier(); if (i > n) return 0; const wchar_t* p; if (_Myres >= 8) p = *(const wchar_t* const*)buffer; else p = buffer; return p[i]; }
#else
    const wchar_t* c_str() const { return _Myres >= 8 ? *(const wchar_t* const*)buffer : (const wchar_t*)buffer; }
#endif
    wchar_t* _Myptr() { return _Myres >= 8 ? *(wchar_t**)buffer : (wchar_t*)buffer; }
    const wchar_t* _Myptr() const { return c_str(); }
    wchar_t& operator[](unsigned i) { if (i > _Mysize) _invalid_parameter_noinfo(); return _Myptr()[i]; }
    const wchar_t& operator[](unsigned i) const { if (i > _Mysize) _invalid_parameter_noinfo(); return _Myptr()[i]; }
    void resize(unsigned n) { if (n <= _Mysize) erase(n, ~0u); else append(n - _Mysize, 0); }
};
}
#include <xlocale>
namespace std { template<> const ctype<wchar_t>& use_facet<ctype<wchar_t> >(const locale&); }
#include <string>
#include <sstream>
#include <memory>
#include <vector>
namespace std {
template<> class vector<wstring, allocator<wstring> > {
public:
#ifdef DAO_EXTERNAL_WSTRING_OPERATIONS
    int unk0;
    wstring* first;
    wstring* last;
    wstring* end;
    explicit vector(unsigned);
    ~vector();
#ifdef DAO_CONSOLE_WSTRING_OPERATIONS
    __forceinline unsigned size() const { wstring* p = first; if (p == 0) return 0; return unsigned(last - p); }
#else
    __forceinline unsigned size() const { return first == 0 ? 0 : unsigned(last - first); }
#endif
    __forceinline wstring& operator[](unsigned index) {
        if (index >= size()) _invalid_parameter_noinfo();
        return first[index];
    }
#else
    int pad[4];
#endif
    void push_back(const wstring&);
};
}

#endif

// Verified nonmember dependencies of the matched class functions.
bool __cdecl WideEqualNoCase(const wchar_t*, const wchar_t*, unsigned);
unsigned int __cdecl Crc32Wide(void*, int);
void* operator_new(unsigned int);
void operator_delete(void*) throw();

namespace ECBase {
class ECString
#ifndef DAO_CREDITS_WSTRING_OPERATIONS
    : public std::wstring
#endif
{
public:
#ifdef DAO_WSTRING_CONCAT_OPERATIONS
    using std::wstring::operator=;
    std::wstring operator+(const std::wstring&) const;

    __forceinline wchar_t& operator[](unsigned index) {
        if (index <= textref().size())
            return textref()[index];
        return textref()[textref().size()];
    }
#endif
#ifdef DAO_CREDITS_WSTRING_OPERATIONS
    char storage[sizeof(std::wstring)];
    operator const std::wstring&() const { return textref(); }
#endif
    static wchar_t s_emptyChars[];
    struct Layout { int unk0; void* data4; int unk8, unkC, unk10, unk14; unsigned capacity18; };
    Layout& layout() { return *(Layout*)this; }
    const Layout& layout() const { return *(const Layout*)this; }
    std::wstring& textref() { return *(std::wstring*)this; }
    const std::wstring& textref() const { return *(const std::wstring*)this; }
    unsigned long long ToInt64();
    bool EqualsNoCase(ECString* other);
    const wchar_t* c_str() const {
        if (layout().capacity18 >= 8)
            return *(const wchar_t**)&layout().data4;
        return (const wchar_t*)&layout().data4;
    }
    bool EqualsNoCase(const wchar_t* str);
    bool PrefixEqualsNoCase(ECString* other, unsigned n);
    bool EqualsNoCase(const wchar_t* s, unsigned count);
    bool operator==(const ECString& other);
    bool operator==(const wchar_t* text);
    bool operator!=(ECString* other);
    int FUN_004C0BF0(unsigned a, unsigned b, void* c, unsigned d, unsigned e);
    bool EndsWith(void* suffix, unsigned n);
    int FUN_004C03F0(const wchar_t* chars, unsigned start, unsigned len);
    int Find(const wchar_t* chars, unsigned start);
    unsigned size() const { return layout().unk14; }
    unsigned int Crc32();
    void Insert(const wchar_t* value, unsigned position);
    ECString* Assign(const wchar_t* value);
    void AssignUtf8(const char*);
    std::string ToUtf8();
    bool StartsWith(wchar_t* s, unsigned n);
    int ReplaceFirst(ECString* from, ECString* to, int start);
    void ReplaceAll(ECString* from, ECString* to);
    static void __cdecl Format(void* dest, unsigned short* format, ...);
#ifdef DAO_CREDITS_WSTRING_OPERATIONS
    __forceinline ~ECString() { textref().~basic_string(); }
#elif defined(DAO_ADOPT_AREA_LOAD_TYPES) || defined(DAO_TOKEN_WSTRING_OPERATIONS) || defined(DAO_ADOPT_STORE_TYPES)
    __forceinline ~ECString() {}
#ifdef DAO_ADOPT_AREA_LOAD_TYPES
    __forceinline explicit ECString(const char* text) : std::wstring(text) {}
#endif
#else
#ifdef DAO_GUI_WSTRING_OPERATIONS
    __forceinline ~ECString() {}
#else
    ~ECString();
#endif
#endif
    ECString FUN_004C3510(long);
    ECString Left(unsigned n);
#ifdef DAO_ADOPT_STORE_TYPES
    __forceinline explicit ECString(const wchar_t* text) : std::wstring(text) {}
#endif
    ECString() {}
#ifdef DAO_GUI_WSTRING_OPERATIONS
    __forceinline ECString(const wchar_t* text) : std::wstring(text) {}
#endif
#ifndef DAO_CREDITS_WSTRING_OPERATIONS
    __forceinline explicit ECString(const std::wstring& text) : std::wstring(text) {}
#endif
    ECString Right(unsigned n);
    int FUN_004C10F0(const wchar_t*, unsigned);
    int FUN_004C10C0(void* chars, int n);
    int FUN_004C1120(void* chars, int n);
    std::wstring Trim(void* chars);
    bool RemoveInvalidCharacters(bool lowercase, bool addAtDot, bool addPunctuation);
    ECString(const char* text, unsigned n);
    void Assign(const char* s);
    int FUN_004C1090(void* delims, unsigned pos);
    void Split(void* delims, void* out);
    __forceinline unsigned GetLength() const { return (unsigned)textref().length(); }
    __forceinline wchar_t CharAt(unsigned i) const {
        if (i > GetLength()) return 0;
        return textref()[i];
    }
    static int __stdcall HasExtensionOfThree(const ECString* self);
    static void __cdecl AssignInt(int, ECString*);
};
}


// Attribute<ECString> spacing proves a 0x1C-byte value with no extra fields.
typedef char ECString_size_must_be_0x1C[sizeof(ECBase::ECString) == 0x1C ? 1 : -1];
