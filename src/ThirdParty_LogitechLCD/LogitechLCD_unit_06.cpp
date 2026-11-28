#include <windows.h>
class CEzLcdPage
{
  public:
    void *GetObjectW(int);
    int FUN_00898490(int, int, int);
};
struct Size
{
    int width;
    int height;
};
typedef Size *(__thiscall *GetSizeFn)(void *);
typedef int(__thiscall *GetTypeFn)(void *);
typedef void(__thiscall *SetPositionFn)(void *, int, int);
// Checks an LCD object's position and sets it.
// From src/ThirdParty_LogitechLCD/0x00898490_FUN_00898490.cpp
// FUNCTION: 0x00898490
int CEzLcdPage::FUN_00898490(int id, int x, int y)
{
    void *object = GetObjectW(id);
    Size size = *((GetSizeFn)(*(void ***)object)[8])(object);
    int type = ((GetTypeFn)(*(void ***)object)[23])(object);
    if ((type == 0 || type == 1 || type == 3) && (x < 0 || y < 0 || size.width + x > 160))
        MessageBoxW(0, L"ERROR: text or progress bar object is out of bounds", L"Logitech LCD", 0x30);
    ((SetPositionFn)(*(void ***)object)[3])(object, x, y);
    return 0;
}

#include "CLCDText.h"

// From src/ThirdParty_LogitechLCD/0x0089AFB0_CLCDText_GetVExtent.cpp
// FUNCTION: 0x0089AFB0
SIZE &CLCDText::GetVExtent()
{
    return m_sizeVExtent;
}

#include "CLCDText.h"

// From src/ThirdParty_LogitechLCD/0x0089AFC0_CLCDText_GetHExtent.cpp
// FUNCTION: 0x0089AFC0
SIZE &CLCDText::GetHExtent()
{
    return m_sizeHExtent;
}

#pragma optimize("s", on)
struct LcdFunctions
{
    void *unk0[6];
    unsigned long(__stdcall *disconnect)(int);
};
extern int DAT_00C3FAD4;
extern LcdFunctions *DAT_00C4DAE4;

// From src/ThirdParty_LogitechLCD/0x00908FDE_lgLcdDisconnect.cpp
// FUNCTION: 0x00908FDE
unsigned long __stdcall lgLcdDisconnect(int connection)
{
    if (!DAT_00C3FAD4)
        return 0x426;
    LcdFunctions *p = DAT_00C4DAE4;
    return p->disconnect(connection);
}
