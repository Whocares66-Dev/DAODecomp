#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include "Console/Console.h"
#include "Console/IConsole.h"
#include "Multithreading/Mutex.h" // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "WStringMap.h"
#include "Map.h"

extern int DAT_00B190A4;

namespace Console
{
extern float s_lineFadeSeconds;
}

namespace Multithreading
{

}

// From src/App/0x00840B30_Console_Console_ClearInput.cpp
// FUNCTION: 0x00840B30
void Console::Console::ClearInput()
{
    unkF8.Assign(reinterpret_cast<const wchar_t*>(&DAT_00B190A4));
}

// From src/App/0x00840D20_Console_Console_SetField_0x7C.cpp
// FUNCTION: 0x00840D20
void Console::Console::SetField_0x7C(int value)
{
    unk7C = value;
}

// From src/App/0x00840D30_Console_Console_SetFont.cpp
// FUNCTION: 0x00840D30
void Console::Console::SetFont(void* font)
{
    unk78 = font;
}

// From src/App/0x00840D70_Console_Console_SetDisabled.cpp
// FUNCTION: 0x00840D70
void Console::Console::SetDisabled(bool disabled)
{
    unk138 = disabled;
}

// From src/App/0x00844120_Console_Console_vfunction14.cpp
// FUNCTION: 0x00844120
void Console::Console::vfunction14(int value)
{
    this->unk13C = value;
}

// From src/App/0x008445D0_Console_Console_Get.cpp
// FUNCTION: 0x008445D0
void* Console::Console::Get()
{
    static ::Console::Console s_instance;
    return &s_instance;
}

// From src/App/0x00841160_Console_Console_PrintQueuedLines.cpp
// FUNCTION: 0x00841160
void Console::Console::PrintQueuedLines()
{
    int row = 2;
    unsigned int count = unkAC.size();
    unsigned int i = 0;
    unk140 = 1;
    if (count > 0) {
        do {
            {
                ECBase::ECString a(unkAC[i]);
                ECBase::ECString g
                    = ((ECBase::ECString(L" [") + a) + ECBase::ECString(L"] ")) + ExecuteCommand(a, true);
                row = row + PrintAt(&g, row, 1, s_lineFadeSeconds);
            }
            i = i + 1;
        } while (i < count);
    }
    unk140 = 0;
}

// From src/App/0x00843F90_Console_Console_Console.cpp
// FUNCTION: 0x00843F90
Console::Console::Console()
    : nameMap(0)
    , unk58(0)
    , unk68(0)
    , unk80(ECBase::ECString())
    , unkAC(0)
    , unkBC(0)
    , unkCC(0)
    , unkDC(0)
    , unk118(true, 0)
{
    unkEC = 0;
    unkEE = 0;
    unkED = 0;
    unkF0 = 0;
    unkF4 = 0;
    unk138 = 0;
    unk114 = 0;
    unk13C = 0;
    unk140 = 0;
}
