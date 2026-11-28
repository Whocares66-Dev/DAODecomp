#include <windows.h>
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)

// FUNCTION: 0x004796B0
bool __stdcall OpenWebPage(ECBase::ECString url)
{
    if (url.Find(L"http", 0) >= 0)
    {
        const wchar_t *file = url.c_str();
        if ((unsigned)ShellExecuteW(0, L"open", file, 0, 0, 5) > 0x20)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    return false;
}

// From src/App/0x004D1F80_Core_ListQueue_ExecuteAndDeleteAll.cpp
// Candidate for 0x004D1F80 Core::ListQueue<?>::ExecuteAndDeleteAll.

namespace ECMemory
{
}

namespace Core
{
class QueueItem
{
  public:
    virtual void Execute();
};

class ListQueue
{
  public:
    int unk0;
    int unk4;
    int size;
    int unk1C;
    int unk20;
    QueueItem *PopFront();
    void ExecuteAndDeleteAll();
};
} // namespace Core

// FUNCTION: 0x004D1F80
void Core::ListQueue::ExecuteAndDeleteAll()
{
    while (this->size != 0)
    {
        Core::QueueItem *item = this->PopFront();
        item->Execute();
        ::operator delete(item);
    }
}

// From src/App/0x004C0050_EngineServices_EngineServices.cpp
// Candidate for 0x004C0050 EngineServices::EngineServices. Check: python
// tools/daocheck.py <this file>
#include "ECLog.h"
#include "NameSlot.h"
#include "EngineServices.h"
#include <windows.h>
#include "Multithreading/Mutex.h" // verified class header (tools/adopt.py)
#include "BuildVersion.h"         // verified class header (tools/adopt.py)
#include "RandomGenerator.h"      // verified class header (tools/adopt.py)

void NoOp();

namespace ECFileAccess
{
class Aliases
{
  public:
    Aliases();
    void Clear();
    unsigned char pad0[4];
};
} // namespace ECFileAccess

namespace Multithreading
{
}

// FUNCTION: 0x004C0050
EngineServices::EngineServices()
{
    NoOp();
    unkE4 = 0;
    log = new ECLog();
    buildVersion = new BuildVersion();
    InitPerformanceFrequency();
    aliases = new ECFileAccess::Aliases();
    for (int i = 0; i < 0x31; ++i)
    {
        names[i] = 0;
    }
    random = new RandomGenerator();
    mutex = new Multithreading::Mutex(true, 0);
}

// From src/App/0x005DF7E0_CClientOptions_VectorIndexOf.cpp
#include <vector>
#include <algorithm>
#include <utility>
class CClientOptions
{
  public:
    std::vector<std::pair<int, int> > records;
    int VectorIndexOf(const std::pair<int, int> &value);
};
// FUNCTION: 0x005DF7E0
int CClientOptions::VectorIndexOf(const std::pair<int, int> &value)
{
    std::vector<std::pair<int, int> >::iterator it = std::find(records.begin(), records.end(), value);
    if (it == records.end())
        return -1;
    return (int)(it - records.begin());
}

// From src/App/0x00840D40_Console_Console_GetLineHeight.cpp
// Candidate for 0x00840D40 Console::Console::GetLineHeight. Check: python
// tools/daocheck.py <this file>

namespace Stub
{
#include "Stub.h"
}

namespace Console
{
class ConsoleSub
{
  public:
    int unk0;
    Stub::Stub *unk4;
};

class Console
{
  public:
    int pad0[0x78 / 4];
    ConsoleSub *unk78;
    int GetLineHeight();
};
} // namespace Console

// FUNCTION: 0x00840D40
int Console::Console::GetLineHeight()
{
    if (unk78 != 0)
    {
        return unk78->unk4->GetDword_0x848();
    }
    return 0;
}
