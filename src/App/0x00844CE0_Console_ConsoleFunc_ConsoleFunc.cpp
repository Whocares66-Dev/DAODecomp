// Candidate for 0x00844CE0 Console::ConsoleFunc::~ConsoleFunc. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
class wstring {
public:
    ~wstring();
};
}

namespace Console {
class ConsoleFunc {
public:
    virtual void* ExecuteNoArguments() = 0;
    virtual void* Execute(void* args) = 0;
    virtual ~ConsoleFunc();
    virtual void vf0C();
    std::wstring unk4;
};
}

// FUNCTION: 0x00844CE0
Console::ConsoleFunc::~ConsoleFunc() {}
