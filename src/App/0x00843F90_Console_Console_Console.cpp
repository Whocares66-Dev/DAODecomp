#include "Console/Console.h"
#include "Console/IConsole.h"
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "WStringMap.h"
#include "Map.h"



namespace Multithreading {

}



// FUNCTION: 0x00843F90
Console::Console::Console() : nameMap(0), unk58(0), unk68(0), unk80(ECBase::ECString()), unkAC(0), unkBC(0), unkCC(0), unkDC(0), unk118(true, 0)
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





