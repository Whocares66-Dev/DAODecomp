#include "ECBase/ECString.h"

class String : public ECBase::ECString {
public:
    void FUN_004C2840(unsigned long, const wchar_t*);
    void FUN_004C0DB0() throw();
    std::wstring& FUN_004C36A0(const std::wstring&);
    std::wstring& append(unsigned long);
};

struct NumericText {
    char storage[sizeof(ECBase::ECString)];
    __forceinline NumericText(unsigned long value) {
        reinterpret_cast<String*>(this)->FUN_004C2840(value, 0);
    }
    __forceinline ~NumericText() throw() {
        reinterpret_cast<String*>(this)->FUN_004C0DB0();
    }
};

// FUNCTION: 0x004C3780
std::wstring& String::append(unsigned long value) {
    NumericText text(value);
    return FUN_004C36A0(*reinterpret_cast<std::wstring*>(&text));
}


