#pragma once

#include <windows.h>
namespace std {
class wstring {
public:
    int unk0;
    wchar_t buf[8];
    unsigned int length;
    unsigned int capacity;
    wstring() {}
    wstring(const wchar_t* s);
    wstring(const wstring& o);
    ~wstring();
    void append(const wchar_t* s);
    void append(const wstring& s);
};
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    vector(unsigned int count);
    ~vector();
    T* back();
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
};
}

namespace ECBase {
class ECString {
public:
    std::wstring text;
    ECString Trim(const wchar_t* chars);
    bool EqualsNoCase(const wchar_t* s);
    void Split(const wchar_t* delims, void* out);
};
}

class InputWord;

class InputWord {
public:
    unsigned int* MakeKeyboard(unsigned int* code, unsigned int* mods);
    unsigned int* MakeMouse(unsigned int* code, unsigned int* mods);
    unsigned int* MakeAxis(unsigned int* code);
    unsigned int* MakeGamepad(unsigned int* code);
    unsigned int* StripModifiers(unsigned int* out) const;
    int GetCode();
    unsigned int GetModifiers() const;
    unsigned int* SetKeyboard(const unsigned int* code);
    unsigned int* SetMouse(const unsigned int* code);
    unsigned int GetState() const;
    void CopyDword(const InputWord* src);
    static InputWord* __cdecl Validated(InputWord* out, unsigned int unused, InputWord* word);
    unsigned int* Parse(ECBase::ECString* text);
    std::wstring ToIniText() const;
    union { unsigned int value; unsigned int word; unsigned short unk0; };
};
