#pragma once
#include "ECBase/ECString.h"
#include <xstring>
#include <stddef.h>
class BuildVersion;
class EclipseGame;
class ECLog;
class NameSlot;
class RandomGenerator;
namespace ECFileAccess
{
class Aliases;
}
namespace Multithreading
{
class Mutex;
}

class EngineServices
{
  public:
    static bool __fastcall CreateServices(EclipseGame *game); // 0x00401F40
    static void InitHooks();                                  // 0x005BDCF0 (folded no-op)
    EngineServices();                                         // 0x004C0050
    static EngineServices *Get();                                       // 0x004BFFC0
    static BuildVersion *GetBuildVersion();                             // 0x004BFFA0
    bool GetByte_0xE4();                                      // 0x004BFF90
    static ECLog *GetLog();                                  // 0x004BFFD0
    __int64 GetMicroseconds();                                // 0x004BFF40
    static RandomGenerator *GetRandomGenerator();                        // 0x004C0030
    void InitPerformanceFrequency();                          // 0x004BFF10
    void LaunchProcess(const ECBase::ECString &app, const ECBase::ECString &cmd, bool postQuit); // 0x004C0260
    ~EngineServices();                                                                           // 0x004C01A0

    BuildVersion *buildVersion;              // +0x0
    ECLog *log;                              // +0x4
    RandomGenerator *random;                 // +0x8
    char pad_000C[0x4];                      // +0xC nothing proves a field here
    unsigned long long performanceFrequency; // +0x10 structs.csv
    ECFileAccess::Aliases *aliases;          // +0x18
    NameSlot *names[49];                     // +0x1C
    Multithreading::Mutex *mutex;            // +0xE0
    bool unkE4;                              // +0xE4

  private:
    BuildVersion *GetBuildVersionInstance() const;       // 0x004621C0, folded getter at +0x0
    ECLog *GetLogInstance() const;                       // 0x00A222A0, folded getter at +0x4
    RandomGenerator *GetRandomGeneratorInstance() const; // 0x007B51E0, folded getter at +0x8
};
typedef char EngineServices_off_buildVersion[offsetof(EngineServices, buildVersion) == 0x0 ? 1 : -1];
typedef char EngineServices_off_log[offsetof(EngineServices, log) == 0x4 ? 1 : -1];
typedef char EngineServices_off_random[offsetof(EngineServices, random) == 0x8 ? 1 : -1];
typedef char EngineServices_off_performanceFrequency[offsetof(EngineServices, performanceFrequency) == 0x10 ? 1 : -1];
typedef char EngineServices_off_aliases[offsetof(EngineServices, aliases) == 0x18 ? 1 : -1];
typedef char EngineServices_off_names[offsetof(EngineServices, names) == 0x1C ? 1 : -1];
typedef char EngineServices_off_mutex[offsetof(EngineServices, mutex) == 0xE0 ? 1 : -1];
typedef char EngineServices_off_unkE4[offsetof(EngineServices, unkE4) == 0xE4 ? 1 : -1];

// Free functions defined in EngineServices.cpp, declared here once for all users.
namespace Clock
{
unsigned long long Microseconds();
} // namespace Clock
