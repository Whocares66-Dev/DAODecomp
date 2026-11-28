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
