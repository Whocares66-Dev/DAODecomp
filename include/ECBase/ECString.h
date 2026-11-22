#pragma once

#include <string.h>
#include <wchar.h>
#pragma intrinsic(wcslen)
#include <windows.h>
#include <stdarg.h>
#include <xstring>
namespace std {
template<> class basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > : public _String_val<wchar_t, allocator<wchar_t> > {
public:
    typedef __w64 unsigned size_type;
    typedef _String_iterator<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > iterator;
    typedef _String_const_iterator<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > const_iterator;
    union { wchar_t buffer[8]; wchar_t* heap; };
    unsigned _Mysize;
    unsigned _Myres;
    __declspec(noinline) basic_string();
    explicit basic_string(const allocator<wchar_t>&) { _Tidy(); }
    void _Eos(unsigned n) { _Mysize = n; _Myptr()[n] = 0; }
    void _Tidy(bool built = false, unsigned newsize = 0) {
        if (built && _Myres >= 8) _Alval.deallocate(*(wchar_t**)buffer, _Myres + 1);
        _Myres = 7;
        _Eos(newsize);
    }
    basic_string(const basic_string&);
    __forceinline basic_string(const wchar_t* s) {
        _Myres = 7; _Mysize = 0; buffer[0] = 0;
        assign(s, (unsigned)wcslen(s));
    }
#pragma intrinsic(wcslen)
    basic_string(const wchar_t*, unsigned);
    ~basic_string() throw() {
        if (_Myres >= 8) ::operator delete(*(void**)buffer);
        _Myres = 7; _Mysize = 0; buffer[0] = 0;
    }
    basic_string& assign(const wchar_t*, unsigned);
    basic_string& assign(const wchar_t*);
    basic_string& assign(const basic_string&);
    basic_string& assign(const basic_string&, unsigned, unsigned);
    template<class It> basic_string& assign(It first, It last) {
        return _Assign(first, last, _Iter_cat(first));
    }
    template<class It> basic_string& _Assign(It first, It last, input_iterator_tag);
    iterator begin() { return iterator(_Myptr(), this); }
    iterator end() { return iterator(_Myptr() + _Mysize, this); }
    basic_string& erase(unsigned = 0, unsigned = ~0u);
    basic_string& insert(unsigned, const wchar_t*, unsigned);
    basic_string& append(unsigned, wchar_t);
    unsigned find(const basic_string&, unsigned) const;
    basic_string& replace(unsigned, unsigned, const basic_string&);
    int compare(unsigned, unsigned, const wchar_t*, unsigned) const;
    basic_string substr(unsigned, unsigned) const;
    // The checked substring used by Trim and Split returns through a hidden output pointer.
    basic_string substr(int offset, int count);
    unsigned size() const { return _Mysize; }
    unsigned length() const { return _Mysize; }
    const wchar_t* c_str() const { return _Myres >= 8 ? *(const wchar_t* const*)buffer : buffer; }
    wchar_t* _Myptr() { return _Myres >= 8 ? *(wchar_t**)buffer : buffer; }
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
    int pad[4];
    void push_back(const wstring&);
};
}

// Verified nonmember dependencies of the matched class functions.
unsigned long long __cdecl __wcstoui64(const wchar_t*, wchar_t**, int);
bool __cdecl WideEqualNoCase(const wchar_t*, const wchar_t*, unsigned);
unsigned int __cdecl Crc32Wide(void*, int);
void* operator_new(unsigned int);
void operator_delete(void*) throw();
int __cdecl FID_conflict___vscprintf_p(const wchar_t*, va_list);

namespace ECBase {
class ECString : public std::wstring {
public:
    static wchar_t s_emptyChars[];
    struct Layout { int unk0; void* data4; int unk8, unkC, unk10, unk14; unsigned capacity18; };
    Layout& layout() { return *(Layout*)this; }
    const Layout& layout() const { return *(const Layout*)this; }
    std::wstring& textref() { return *this; }
    const std::wstring& textref() const { return *this; }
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
    ~ECString();
    ECString Left(unsigned n);
    ECString() {}
    ECString Right(unsigned n);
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
