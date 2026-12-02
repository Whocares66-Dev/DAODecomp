#include "Console/Console.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// the exe calls the history vector's size out of line (0x008714C0)
template <> std::vector<ECBase::ECString>::size_type std::vector<ECBase::ECString>::size() const;

// From src/App/0x00841B20_Console_Console_NavigateHistory.cpp
// FUNCTION: 0x00841B20
void Console::Console::NavigateHistory(bool previous)
{
    if (history.InlineSize() == 0 || unkEE == 1 || isOpen == 0)
    {
        _ReadWriteBarrier();
        return;
    }

    if (previous == true)
    {
        --historyIndex;
        if (historyIndex < 0)
            historyIndex = 0;
    }
    else
    {
        ++historyIndex;
        int index = historyIndex;
        if (index >= (int)history.size())
        {
            historyIndex = history.size();
            inputLine.Assign(L"");
            _ReadWriteBarrier();
            return;
        }
    }
    inputLine = *static_cast<ECBase::ECString *>(history.At(historyIndex));
}
