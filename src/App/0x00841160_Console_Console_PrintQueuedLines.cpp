#include "Console/Console.h"

namespace Console {
extern float s_lineFadeSeconds;
}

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
                ECBase::ECString g = ((ECBase::ECString(L" [") + a) + ECBase::ECString(L"] ")) + ExecuteCommand(a, true);
                row = row + PrintAt(&g, row, 1, s_lineFadeSeconds);
            }
            i = i + 1;
        } while (i < count);
    }
    unk140 = 0;
}
