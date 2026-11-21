#pragma once

namespace std {
class wstring {
    int storage[7];
public:
    wstring();
    ~wstring();
    wstring& operator=(const wchar_t* s);
};
}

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
