#pragma once

// Legacy callers may isolate this declaration by remapping std before inclusion.
#if !defined(_XSTRING_) || defined(std)
namespace std {
class wstring {
    int storage[7];
public:
    wstring();
    ~wstring();
    wstring& operator=(const wchar_t* s);
};
}

#endif

namespace Console {
class ConsoleFunc {
public:
    ConsoleFunc(const wchar_t* name);
    virtual void* ExecuteNoArguments() = 0;
    virtual void* Execute(void* args) = 0;
    virtual ~ConsoleFunc();
    virtual const std::wstring& vf0C() { return unk4; }
    std::wstring unk4;
};
}
