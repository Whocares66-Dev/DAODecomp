#include <wchar.h>

struct Settings {
    const wchar_t* name;
    int a, b, c, d, e, f, g, h, i;
};

struct Pair { int a, b; };
class CEzLcdPage;
class LogitechLCDState { public: void Reset(); };
class CLCDManager {
public:
    int FUN_00898D50(const Settings*, int);
};
class CLCDOutput {
public:
    char pad0[0xd0];
    void LockScreen(CEzLcdPage*);
};

class CEzLcd {
public:
    virtual void vf00();
    virtual void vf04();
    int unk4, unk8;
    wchar_t name[260];
    CLCDOutput lcdOutput;
    CEzLcdPage* page;
    char pad2E8[0x10];
    int unk2F8, unk2FC, unk300, unk304;
    int unk308, unk30C, unk310, unk314;
    int unk318, unk31C, unk320, unk324;
    Pair* unk328;
    int unk32C, unk330, unk334, unk338;

    void AddNewPage();
    int ModifyControlsOnPage(int);
    int Initialize(const wchar_t*, int, int, Pair*, int, int);
};

// FUNCTION: 0x00897C80
int CEzLcd::Initialize(const wchar_t* nameIn, int p2, int p3,
                      Pair* volatile p4, int p5, int p6)
{
    if (unk2F8 != 0)
        return 0x80004005;

    unk4 = p5;
    unk8 = p6;
    wcscpy_s(name, 260, nameIn);

    ((volatile int&)unk300) = 1;
    ((volatile int&)unk304) = 0;
    ((volatile int&)unk334) = 0x80000000;
    ((volatile int&)unk338) = 0x80000000;
    // Read this argument between the sentinel and button-state initialization.
    Pair* p4Copy = p4;
    ((volatile int&)unk308) = 0;
    ((volatile int&)unk318) = 0;
    ((volatile int&)unk30C) = 0;
    ((volatile int&)unk31C) = 0;
    ((volatile int&)unk310) = 0;
    ((volatile int&)unk320) = 0;
    ((volatile int&)unk314) = 0;
    ((volatile int&)unk324) = 0;
    ((volatile int&)unk32C) = p3;
    unk328 = p4Copy;
    unk330 = p2;
    page = 0;
    unk2FC = 0;

    AddNewPage();
    ModifyControlsOnPage(0);
    ((LogitechLCDState*)&lcdOutput)->Reset();
    lcdOutput.LockScreen(page);

    Settings s;
    int c, d;
    if (unk328) {
        c = unk328->a;
        d = unk328->b;
    } else {
        c = 0;
        d = 0;
    }
    s.name = name;
    s.a = unk32C;
    s.b = unk330;
    s.c = c;
    s.d = d;
    s.f = 0;
    s.g = 0;
    s.h = 0;
    s.i = 0;
    if (((CLCDManager*)&lcdOutput)->FUN_00898D50(&s, 0) < 0) {
        unk304 = 0;
        return 0x80004005;
    }
    unk300 = 0;
    unk304 = 1;
    return 0;
}
