#include "Console/TemplateConsoleFunc.h"

namespace Stub {
class Stub {
public:
    unsigned GetDword_0x848();
};
}

namespace Console {
class Holder {
public:
    int unk0;
    Stub::Stub* unk4;
    int pad0[(0x80c - 8) / 4];
    unsigned unk80C;
    Stub::Stub* GetFont() { return unk4; }
    unsigned GetHeight() { return unk80C; }
};

class Console {
public:
    int pad0[0x78 / 4];
    Holder* unk78;
    void GetLineScreenPosition(int* outX, int* outY, int mode, int index, float x);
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
    int pad0[5];
    int unk18;
    int unk1C;
    float unk20;
    void UpdateColor();
};
}

// From src/App/0x00840C20_Console_Console_GetLineScreenPosition.cpp
// FUNCTION: 0x00840C20
void Console::Console::GetLineScreenPosition(int* outX, int* outY, int mode, int index, float x)
{
    float left = x + 5.0;
    float y = 0.0f;
    switch (mode) {
    case 0:
        y = (float)unk78->GetFont()->GetDword_0x848() * index;
        break;
    case 1:
        y = (float)unk78->GetHeight() - (float)unk78->GetFont()->GetDword_0x848() * (index + 1);
        break;
    }
    *outX = (unsigned)left;
    *outY = (unsigned)y;
}

// From src/App/0x00844BC0_Console_ConsoleString_Update.cpp
// FUNCTION: 0x00844BC0
bool Console::ConsoleString::Update(float dt)
{
    unk20 = unk20 - dt;
    if (unk18 == 0) {
        return false;
    }
    UpdateColor();
    if (unk20 < 0.0f) {
        return false;
    }
    return true;
}

// From src/App/0x00844CB0_Console_TemplateConsoleFunc_TemplateConsoleFunc.cpp
// FUNCTION: 0x00844CB0
template<>
Console::TemplateConsoleFunc<const wchar_t* (*)(const wchar_t*)>::TemplateConsoleFunc(
    const ECBase::ECString& name, const wchar_t* (*function)(const wchar_t*), bool flag)
    : ConsoleFunc(name)
{
    this->flag = flag;
    this->function = function;
}
