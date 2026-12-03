#include <windows.h>
typedef struct
{
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70(DWORD);
    void FUN_008985E0(int, int);
    int FUN_008986E0();
} LCD;
typedef struct
{
    char pad0[0x214];
    LCD lcd;
    int FUN_008974F0(int);
} Object;
// Updates the embedded object and returns its status as an HRESULT.
// From src/ThirdParty_LogitechLCD/0x008974F0_FUN_008974F0.cpp
// FUNCTION: 0x008974F0
int Object::FUN_008974F0(int arg)
{
    LCD *p = &lcd;
    p->FUN_008985E0(arg, 0);
    p->v70(GetTickCount());
    return p->FUN_008986E0() == 1 ? 0 : 0x80004005;
}

#include "CEzLcd.h"

// Tries the requested LCD mode, then tries the fallback modes in priority
// order.
// From src/ThirdParty_LogitechLCD/0x00897530_FUN_00897530.cpp
// FUNCTION: 0x00897530
int CEzLcd::FUN_00897530(int mode)
{
    unk338 = mode;
    if (lcdOutput.FUN_008988A0(mode, 0))
    {
        if (unk334 != mode && !FUN_008974F0(mode))
        {
            unk334 = mode;
            return 0;
        }
    }
    else
    {
        if (lcdOutput.FUN_008988A0(8, 0))
        {
            if (unk334 != 8 && !FUN_008974F0(8))
                unk334 = 8;
        }
        else if (lcdOutput.FUN_008988A0(4, 0))
        {
            if (unk334 != 4 && !FUN_008974F0(4))
                unk334 = 4;
        }
        else if (lcdOutput.FUN_008988A0(1, 0))
        {
            if (unk334 != 1 && !FUN_008974F0(1))
                unk334 = 1;
        }
        else if (lcdOutput.FUN_008988A0(2, 0))
        {
            if (unk334 != 2 && !FUN_008974F0(2))
                unk334 = 2;
        }
        else if (lcdOutput.FUN_008988A0(0x80000000, 0))
        {
            if (unk334 != 0x80000000 && !FUN_008974F0(0x80000000))
                unk334 = 0x80000000;
        }
    }
    return 0x80004005;
}

// 0x008E0E8B memmove_s; the original calls it with four stack arguments.
int __cdecl memmove_s(void *dst, size_t dstSize, const void *src, size_t count);

// Moves a range of 4-byte elements to the tail of a buffer.
// From src/ThirdParty_LogitechLCD/0x00897740_FUN_00897740.cpp
// FUNCTION: 0x00897740
void *FUN_00897740(const int *first, const int *last, int *end)
{
    int count = (int)(last - first);
    int *dst = end - count;
    if (count > 0)
        memmove_s(dst, count * 4, first, count * 4);
    return dst;
}

#include "CEzLcd.h"

// Selects a page by index and locks it on the LCD.
// From src/ThirdParty_LogitechLCD/0x008978D0_FUN_008978D0.cpp
// FUNCTION: 0x008978D0
int CEzLcd::FUN_008978D0(int index)
{
    if (index >= unk2F8)
        return 0;
    page = *(pages.begin() + index);
    ((LogitechLCDState *)&lcdOutput)->Reset();
    lcdOutput.LockScreen(page);
    unk2FC = index;
    return 1;
}

#include "Graphics/MaterialParameterBlock.h"

// From src/ThirdParty_LogitechLCD/0x00898550_FUN_00898550.cpp
// FUNCTION: 0x00898550
void Graphics::MaterialParameterBlock::WriteFloatParameter(void *param, void *src)
{
    WriteParameter(param, src, 0);
}

#include <new>
// The verified header omits the runtime constructor. This call interface
// supplies its thiscall ABI without redefining std::bad_alloc.
struct BadAllocConstructor
{
    void FUN_00401040(int);
};
int DAT_00B93078;
// The exe's out-of-line std::bad_alloc::bad_alloc(const char *) (the stock header's is inline). Constructed in
// place without the null test the stock placement new carries (its operator new may not return null).
struct InPlace
{
};
inline void *operator new(size_t, InPlace, void *where)
{
    return where;
}
inline void operator delete(void *, InPlace, void *)
{
}
// NONMATCHING: 35 bytes differ; the stock bad_alloc constructor is inline in <exception>, so it cannot be emitted standalone: placement construction adds a null test of this and copies the message argument before passing its address
// FUNCTION: 0x00401040
void BadAllocConstructor::FUN_00401040(int message)
{
    new (InPlace(), this) std::bad_alloc((const char *)message);
}

__declspec(noreturn) void __stdcall _CxxThrowException(void *, void *);
// Allocates storage for four-byte elements, checking for overflow.
// From src/ThirdParty_LogitechLCD/0x00898B90_FUN_00898B90.cpp
// FUNCTION: 0x00898B90
void *__stdcall FUN_00898B90(unsigned int count)
{
    if (count <= 0)
        count = 0;
    else if (0xffffffffu / count < 4)
    {
        unsigned int local[3];
        reinterpret_cast<BadAllocConstructor *>(local)->FUN_00401040(0);
        _CxxThrowException(reinterpret_cast<std::bad_alloc *>(local), &DAT_00B93078);
    }
    count *= 4;
    return ::operator new(count);
}

// Candidate for 0x00899830 FUN_00899830.
// From src/ThirdParty_LogitechLCD/0x00899830_FUN_00899830.cpp
// FUNCTION: 0x00899830
void __stdcall FUN_00899830(unsigned *destination, const unsigned *source)
{
    if (destination != 0)
        *destination = *source;
}

#include "CLCDStreamingText.h"

// From src/ThirdParty_LogitechLCD/0x00899E10_CLCDStreamingText_Show.cpp
// FUNCTION: 0x00899E10
void CLCDStreamingText::Show(BOOL bShow)
{
    CLCDCollection::Show(bShow);
}

#include <windows.h>
#include <string.h>
#include <wchar.h>

// Recreates the font with a replacement face name.
// From src/ThirdParty_LogitechLCD/0x00899E40_FUN_00899E40.cpp
// FUNCTION: 0x00899E40
void __fastcall FUN_00899E40(void *self, void *, const wchar_t *name)
{
    if (name)
    {
        LOGFONTW font;
        memset(&font, 0, sizeof(font));
        HFONT *current = (HFONT *)((char *)self + 0x98);
        GetObjectW(*current, sizeof(font), &font);
        DeleteObject(*current);
        *current = 0;
        wcsncpy_s(font.lfFaceName, 32, name, 32);
        *current = CreateFontIndirectW(&font);
    }
}

struct FUN_00899FE0
{
    char pad0[0x9c];
    int unk9C;
    void Set(int value);
};

// From src/ThirdParty_LogitechLCD/0x00899FE0_FUN_00899FE0.cpp
// FUNCTION: 0x00899FE0
void FUN_00899FE0::Set(int value)
{
    unk9C = value;
}

struct FUN_00899FF0_Class
{
    int pad00[17];
    int unk44;
    void FUN_00899FF0(int value);
};

// From src/ThirdParty_LogitechLCD/0x00899FF0_FUN_00899FF0.cpp
// FUNCTION: 0x00899FF0
void FUN_00899FF0_Class::FUN_00899FF0(int value)
{
    unk44 = value;
}

#include <new>
#include "Graphics/IMemoryFootprint.h" // verified class header (tools/adopt.py)

namespace Graphics
{
}

namespace Physics
{
class JointPrototype : public Graphics::IMemoryFootprint
{
  public:
    JointPrototype();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~JointPrototype();
    JointPrototype *ScalarDeletingDtor(unsigned flags);
};
} // namespace Physics

// From src/ThirdParty_LogitechLCD/0x0089A510_FUN_0089A510.cpp
// FUNCTION: 0x0089A510
Physics::JointPrototype *Physics::JointPrototype::ScalarDeletingDtor(unsigned flags)
{
    this->JointPrototype::~JointPrototype();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

#include <windows.h>
#include <string.h>
#include <wchar.h>
class CLCDText
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void SetFont(LOGFONTW *font);
    char pad4[0x4c];
    HFONT unk50;
    void SetFontFaceName(const wchar_t *name);
};
// Copies the font face name into the current font and applies it.
// From src/ThirdParty_LogitechLCD/0x0089AE30_FUN_0089AE30.cpp
// FUNCTION: 0x0089AE30
void CLCDText::SetFontFaceName(const wchar_t *name)
{
    if (name)
    {
        LOGFONTW font;
        memset(&font, 0, sizeof(font));
        GetObjectW(unk50, sizeof(font), &font);
        wcsncpy_s(font.lfFaceName, 32, name, 32);
        SetFont(&font);
    }
}

#include <windows.h>
#pragma optimize("s", on)
extern HMODULE DAT_00C3F9C8;
extern int DAT_00C4DAE4;
// Releases the loaded library and clears its associated state.
// From src/ThirdParty_LogitechLCD/0x00908EB5_FUN_00908EB5.cpp
// FUNCTION: 0x00908EB5
int FUN_00908EB5()
{
    if (DAT_00C3F9C8)
    {
        FreeLibrary(DAT_00C3F9C8);
        DAT_00C3F9C8 = 0;
    }
    DAT_00C4DAE4 = 0;
    return 1;
}

#include <windows.h>
extern const char *DAT_00C16A84;
extern HMODULE DAT_00C3F9C8;
extern FARPROC DAT_00C3F9CC;
extern BYTE DAT_00C3F9D0[260];
extern int DAT_00C4DAE4;
int FUN_00908EB5();
#pragma optimize("s", on)
#pragma optimize("y", off)
// Opens the registered library and retrieves its interface.
// From src/ThirdParty_LogitechLCD/0x00908ED7_FUN_00908ED7.cpp
// FUNCTION: 0x00908ED7
int FUN_00908ED7()
{
    HKEY key;
    DWORD type, size;
    int result = 0;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, DAT_00C16A84, 0, KEY_READ, &key) == ERROR_SUCCESS)
    {
        size = 260;
        if (RegQueryValueExA(key, 0, 0, &type, DAT_00C3F9D0, &size) == ERROR_SUCCESS &&
            (DAT_00C3F9C8 = LoadLibraryA((char *)DAT_00C3F9D0)) != 0)
        {
            DAT_00C3F9CC = GetProcAddress(DAT_00C3F9C8, "GetInterface");
            if (DAT_00C3F9CC)
            {
                DAT_00C4DAE4 = ((int(__stdcall *)(int))DAT_00C3F9CC)(3);
                result = DAT_00C4DAE4 != 0;
            }
            if (!result)
                FUN_00908EB5();
        }
        RegCloseKey(key);
    }
    return result;
}
