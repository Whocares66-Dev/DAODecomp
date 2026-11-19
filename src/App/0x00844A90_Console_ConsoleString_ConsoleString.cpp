// Candidate for 0x00844A90 Console::ConsoleString::~ConsoleString. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
class wstring {
public:
    ~wstring();
};
}

namespace Console {
class ConsoleString {
public:
    virtual ~ConsoleString();
    virtual bool Update(float dt);
    virtual void vf08();
    virtual void* GetColor();
    virtual void vf10();
    virtual void vf14();
    virtual void SetText(void* text);
    std::wstring text;
};
}

// FUNCTION: 0x00844A90
Console::ConsoleString::~ConsoleString()
{
}
