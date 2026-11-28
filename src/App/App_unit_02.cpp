#include "Console/Console.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// the exe calls the history vector's size out of line (0x008714C0)
template <> std::vector<ECBase::ECString>::size_type std::vector<ECBase::ECString>::size() const;

// From src/App/0x00841B20_Console_Console_NavigateHistory.cpp
// FUNCTION: 0x00841B20
void Console::Console::NavigateHistory(bool previous)
{
    if (unkBC.InlineSize() == 0 || unkEE == 1 || unkEC == 0)
    {
        _ReadWriteBarrier();
        return;
    }

    if (previous == true)
    {
        --unkF4;
        if (unkF4 < 0)
            unkF4 = 0;
    }
    else
    {
        ++unkF4;
        int index = unkF4;
        if (index >= (int)unkBC.size())
        {
            unkF4 = unkBC.size();
            unkF8.Assign(L"");
            _ReadWriteBarrier();
            return;
        }
    }
    unkF8 = *static_cast<ECBase::ECString *>(unkBC.At(unkF4));
}
