#include "Console/ConsoleFunc.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"

namespace Console {


class Console {
public:
    int pad0[0xcc / 4];
    ECBase::ECDynArray<ECBase::ECString> unkCC;
    ECBase::ECDynArray<ConsoleFunc*> unkDC;
    void FindMatchingFunctions(void* prefix);
    void* GetMatchingNames(void* prefix);
};
}

// FUNCTION: 0x00843AF0
void* Console::Console::GetMatchingNames(void* prefix)
{
    Console* self = this;
    int count;
    FindMatchingFunctions(prefix);
    unkCC.Clear(false);
    count = self->unkDC.size();
    for (unsigned i = 0; (int)i < count; ++i) {
        ConsoleFunc** p = (ConsoleFunc**)self->unkDC.GetOrDefault(i);
        const ECBase::ECString& value = (*p)->vf0C();
        unkCC.push_back(value);
    }
    return &unkCC;
}
