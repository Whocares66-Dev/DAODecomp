#include <windows.h>

namespace std {
class wstring {
public:
    int unk0;
    wchar_t buf[8];
    unsigned int length;
    unsigned int capacity;
    ~wstring();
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
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

class InputWord;
class InputNames {
public:
    static InputNames* Get();
    bool HasName(const ECBase::ECString& name);
    InputWord WordOf(const ECBase::ECString& name);
};

class InputWord {
public:
    unsigned int* Parse(ECBase::ECString* text);
    unsigned int value;
};

__forceinline ECBase::ECString* ElemAt(std::vector<std::wstring>& v, unsigned int i) {
    return (v.first == 0 || i >= v.size())
        ? (ECBase::ECString*)&ECBase::ECDynArray<ECBase::ECString>::s_default
        : (ECBase::ECString*)(v.first + i);
}

// FUNCTION: 0x008823C0
unsigned int* InputWord::Parse(ECBase::ECString* text) {
    value = 0;
    std::vector<std::wstring> parts(0);
    text->Split(L"+", &parts);
    if (parts.size() != 0) {
        unsigned int flags = 0;
        for (unsigned int i = 0; i < parts.size() - 1; ++i) {
            if (ElemAt(parts, i)->Trim(L" \t").EqualsNoCase(L"shift")) { flags |= 0x100000; } else {
            if (ElemAt(parts, i)->Trim(L" \t").EqualsNoCase(L"control")) { flags |= 0x200000; } else {
            if (ElemAt(parts, i)->Trim(L" \t").EqualsNoCase(L"alt")) flags |= 0x400000;
            }}
        }
        ECBase::ECString last = ((ECBase::ECString*)parts.back())->Trim(L" \t");
        if (InputNames::Get()->HasName(last)) {
            value = InputNames::Get()->WordOf(last).value | flags;
        }
    }
    return &value;
}
