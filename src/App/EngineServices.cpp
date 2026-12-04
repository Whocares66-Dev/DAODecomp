// The original translation unit of the object 0x004BFF10..0x004C0950 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "EngineServices.h"
#include <windows.h>
#include <new>
#include <string.h>
#include "ECFileAccess/Aliases.h"
#include "ECLog.h"
#include "NameSlot.h"
#include "Multithreading/Mutex.h"
#include "BuildVersion.h"
#include "RandomGenerator.h"

EngineServices *g_services;

#include "Clock.h"

extern EngineServices *g_services;

#include "ECFileAccess/FileAccess.h"
#include "ECFileAccess/DirectoryEntry.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECList.h"
#include <wchar.h>
#undef RemoveDirectory
#undef DeleteFile
#undef CopyFile

template __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair();

template __declspec(noinline) void std::list<ECFileAccess::DirectoryEntry>::push_back(
    const ECFileAccess::DirectoryEntry &);

__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : lastWriteTime(0), fileSize(0), isDirectory(0)
{
}

extern ECBase::ECString g_emptyString;

__declspec(noinline) ECFileAccess::Aliases *__fastcall GetServiceAliases(EngineServices *services)
{
    return services->aliases;
}

namespace ECFileAccess
{
bool __stdcall FindLanguageEntry(const ECBase::ECString *path, void *unused, ECBase::ECString *wanted,
                                 ECBase::ECDynArray<ECBase::ECString> *fallbacks, ECBase::ECString *out);

bool DeleteFile(const ECBase::ECString &path) throw();

bool RemoveDirectory(const ECBase::ECString *path);

bool CopyFile(const ECBase::ECString &source, const ECBase::ECString &destination, bool failIfExists);

bool CreateDirectory(const ECBase::ECString &path, bool recursive);

bool FindFiles(const ECBase::ECString &path, const ECBase::ECString &pattern, ECBase::ECList<DirectoryEntry> &files,
               bool sort);

bool FindAllFiles(const ECBase::ECString *path, ECBase::ECList<DirectoryEntry> *files, bool sort);

bool DeleteTree(const ECBase::ECString &path, bool a, bool b, bool c, bool d);

} // namespace ECFileAccess

static __forceinline const wchar_t &LastPathCharacter(const ECBase::ECString &path)
{
    unsigned int length = path.size();
    unsigned int index = length - 1;
    if (index <= length)
    {
        return path.c_str()[index];
    }
    return path.c_str()[length];
}

#include "Core/ListQueue.h"
#include <algorithm>
#include <utility>
#include "Console/Console.h"
#include "GraphicsStructures/Font.h"
#include "CGameObjectArray.h"
#include "World.h"
#include "GraphicsDriver.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "CClientExoApp.h"
#include "GameModeController.h"
#include "SoundProjectMap.h"
#include <xlocale>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <sstream>
#include <vector>
#pragma intrinsic(wcslen)
#include "ECMemory/ECMemory.h"
#include "ECMemory/Pools.h"
#include "ScriptVariableNames.h"
#include "ClampedUnitFloat.h"
#include "Rect.h"

// FUNCTION: 0x004BFF10
__declspec(noinline) void EngineServices::InitPerformanceFrequency()
{
    LARGE_INTEGER freq;
    if (QueryPerformanceFrequency(&freq) == 1)
    {
        performanceFrequency = freq.QuadPart;
    }
}

// FUNCTION: 0x004BFF40
__int64 EngineServices::GetMicroseconds()
{
    LARGE_INTEGER counter;
    if (QueryPerformanceCounter(&counter) == 1)
    {
        unsigned __int64 scaled = counter.QuadPart * 1000000;
        return scaled / performanceFrequency;
    }
    return 0;
}

// From src/App/0x004BFF90_EngineServices_GetByte_0xE4.cpp
// FUNCTION: 0x004BFF90
bool EngineServices::GetByte_0xE4()
{
    return unkE4;
}

// From src/App/0x004BFFA0_EngineServices_GetBuildVersion.cpp
// FUNCTION: 0x004BFFA0
int EngineServices::GetBuildVersion()
{
    if (g_services != 0)
    {
        return reinterpret_cast<int>(g_services->GetBuildVersionInstance());
    }
    return 0;
}

// From src/App/0x004BFFC0_EngineServices_Get.cpp
// FUNCTION: 0x004BFFC0
void *EngineServices::Get()
{
    return g_services;
}

// From src/App/0x004BFFD0_EngineServices_GetLog.cpp
// FUNCTION: 0x004BFFD0
void *EngineServices::GetLog()
{
    if (g_services != 0)
    {
        return g_services->GetLogInstance();
    }
    return 0;
}

// FUNCTION: 0x004BFFF0
unsigned __int64 Clock::Microseconds()
{
    if (g_services != 0)
        return g_services->GetMicroseconds();
    return 0;
}

// FUNCTION: 0x004C0010
ECFileAccess::Aliases *ECFileAccess::Aliases::Get()
{
    EngineServices *services = g_services;
    if (services != 0)
    {
        return GetServiceAliases(services);
    }
    return 0;
}

// From src/Network/0x004C0030_EngineServices_GetRandomGenerator.cpp
// FUNCTION: 0x004C0030
void *EngineServices::GetRandomGenerator()
{
    if (g_services != 0)
        return g_services->GetRandomGeneratorInstance();
    return 0;
}

// From src/App/0x004C0050_EngineServices_EngineServices.cpp
// Candidate for 0x004C0050 EngineServices::EngineServices. Check: python
// tools/daocheck.py <this file>

// FUNCTION: 0x004C0050
EngineServices::EngineServices()
{
    EngineServices::InitHooks();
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

// folded in the exe with Core::ListQueue<?>::PopFront (0x005671E0)
template <> inline __declspec(noinline) void *Core::ListQueue<void *>::PopFront() throw()
{
    if (!this->empty())
    {
        void *value = this->std::list<void *>::front();
        this->erase(this->begin());
        return value;
    }
    return defaultValue;
}

class Command;

// From src/App/0x004C01A0_EngineServices_EngineServices.cpp
// FUNCTION: 0x004C01A0
EngineServices::~EngineServices()
{
    if (buildVersion != 0)
    {
        delete buildVersion;
        buildVersion = 0;
    }
    ECLog *l = log;
    if (l != 0)
    {
        delete l;
        log = 0;
    }
    ECFileAccess::Aliases *a = aliases;
    if (a != 0)
    {
        delete a;
        aliases = 0;
    }
    for (int i = 0; i < 0x31; ++i)
    {
        NameSlot *w = names[i];
        if (w != 0)
        {
            delete w;
            names[i] = 0;
        }
    }
    RandomGenerator *r = random;
    if (r != 0)
    {
        delete r;
        random = 0;
    }
    Multithreading::Mutex *m = mutex;
    if (m != 0)
    {
        delete m;
        mutex = 0;
    }
}

// FUNCTION: 0x004C0260
void EngineServices::LaunchProcess(const ECBase::ECString &app, const ECBase::ECString &cmd, bool postQuit)
{
    PROCESS_INFORMATION pi;
    STARTUPINFOW si;
    memset(&si, 0, sizeof(si));
    si.cb = sizeof(si);
    // The executable clears these bytes of si again after setting cb.
    memset(&si, 0, sizeof(pi));
    unsigned len = cmd.size();
    wchar_t *buf = new wchar_t[len + 1];
    const wchar_t *s = cmd.c_str();
    wchar_t *d = buf;
    wchar_t c;
    do
    {
        c = *s;
        *d = c;
        ++s;
        ++d;
    } while (c != 0);
    buf[cmd.size()] = 0;
    BOOL ok = CreateProcessW(app.c_str(), buf, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi);
    if (ok && postQuit)
    {
        PostQuitMessage(0);
    }
    delete[] buf;
}

__declspec(noinline) BuildVersion *EngineServices::GetBuildVersionInstance() const
{
    return buildVersion;
}

__declspec(noinline) ECLog *EngineServices::GetLogInstance() const
{
    return log;
}

__declspec(noinline) RandomGenerator *EngineServices::GetRandomGeneratorInstance() const
{
    return random;
}

// VC8's counted swprintf wrapper from <swprintf.inl>, emitted beside its callers.
// FUNCTION: 0x004C0330 swprintf
int dao_emit_swprintf_counted(wchar_t *buffer, size_t count, const wchar_t *format)
{
    return swprintf(buffer, count, format);
}

// FUNCTION: 0x004C0350
bool WideEqualNoCase(const wchar_t *a, const wchar_t *b, unsigned count)
{
    unsigned i = 0;
    if (count > 0)
    {
        const wchar_t *pb = b;
        int off = (int)a - (int)pb;
        do
        {
            wchar_t ca = *(const wchar_t *)((unsigned)pb + off);
            wchar_t cb = pb[0];
            if (ca != cb)
            {
                if ((unsigned short)(ca - 0x41) <= 0x19)
                {
                    ca = ca + 0x20;
                }
                if ((unsigned short)(cb - 0x41) <= 0x19)
                {
                    cb = cb + 0x20;
                }
                if (ca != cb)
                {
                    return false;
                }
            }
            ++i;
            ++pb;
        } while (i < count);
    }
    return true;
}

// From src/Core/0x004CA9A0_Crc32Wide.cpp
extern const unsigned int g_crc32Table[256];

// From src/Core/0x0053DEF0_RandomUnitFloat.cpp
// Candidate for 0x0053DEF0 RandomUnitFloat. Check: python tools/daocheck.py
// <this file>

extern unsigned int g_randomState;

// The script variable name entry registered under key in a name table (the global table when table is null),
// or the default entry.
// FUNCTION: 0x004C08D0
void *FUN_004C08D0(void *table, int key)
{
    if (table)
        return *static_cast<ScriptVariableNames *>(table)->entries.GetOrDefault(key);
    return *ScriptVariableNames::s_instance.entries.GetOrDefault(key);
}
