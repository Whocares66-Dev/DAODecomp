namespace std {
class wstring {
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
    virtual void vf0C();
    std::wstring unk4;
};
}

// FUNCTION: 0x00844C10
Console::ConsoleFunc::ConsoleFunc(const wchar_t* name) {
    unk4 = name;
}
