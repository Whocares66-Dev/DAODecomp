#include "GFxResource.h"  // verified class header (tools/adopt.py)

extern int DAT_00C16DB0[];
extern int DAT_00C15F64[];
int __stdcall FUN_0090E7B0(const char**);

// Calls virtual slot 0 to get an object, then calls its slot 2 (tail call) if non-null.
struct GRefTarget {
    virtual void v0();
    virtual void v1();
    virtual void v2(int a, int b);
};

struct GFxSharedState {
    virtual GRefTarget* GetTarget();

// From src/ThirdParty_Scaleform/0x0090C2C0_FUN_0090C2C0.cpp
// FUNCTION: 0x0090C2C0
    void FUN_0090C2C0(int a, int b);
};

void GFxSharedState::FUN_0090C2C0(int a, int b)
{
    GRefTarget* p = GetTarget();
    if (p)
        p->v2(a, b);
}

// From src/ThirdParty_Scaleform/0x0090C340_FUN_0090C340.cpp
// FUNCTION: 0x0090C340
bool FUN_0090C340(unsigned type, int* out)
{
    if (type < 0x55) *out = DAT_00C16DB0[type];
    else if (type - 1000 <= 5) *out = DAT_00C15F64[type];
    else *out = 0;
    return *out != 0;
}

// From src/ThirdParty_Scaleform/0x0090C3A0_FUN_0090C3A0.cpp
// FUNCTION: 0x0090C3A0
bool __cdecl FUN_0090C3A0(const char* path)
{
    if (!path || !*path) return true;
    int c = FUN_0090E7B0(&path);
    if (c == '/' || c == '\\') return true;
    while (c) {
        if (c == ':') {
            c = FUN_0090E7B0(&path);
            if (c == '/' || c == '\\') return true;
        } else if (c == '/' || c == '\\') {
            return false;
        }
        c = FUN_0090E7B0(&path);
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x0090D640_FUN_0090D640.cpp
// FUNCTION: 0x0090D640
void __fastcall FUN_0090D640(GFxResource** param)
{
    if (param[0] != 0)
        param[0]->Release();
    if (param[1] != 0)
        param[1]->Release();
}
