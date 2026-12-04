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
template <> __declspec(noinline) void *Core::ListQueue<void *>::PopFront() throw()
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

// folded in the exe with Stub::GetDword_0x8 (0x007B51E0)
template <> __declspec(noinline) unsigned int Core::ListQueue<Command *>::GetSize() const
{
    return this->size();
}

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

const unsigned int g_crc32Table[256] = {
    0,          0x77073096, 0xee0e612c, 0x990951ba, 0x76dc419,  0x706af48f, 0xe963a535, 0x9e6495a3, 0xedb8832,
    0x79dcb8a4, 0xe0d5e91e, 0x97d2d988, 0x9b64c2b,  0x7eb17cbd, 0xe7b82d07, 0x90bf1d91, 0x1db71064, 0x6ab020f2,
    0xf3b97148, 0x84be41de, 0x1adad47d, 0x6ddde4eb, 0xf4d4b551, 0x83d385c7, 0x136c9856, 0x646ba8c0, 0xfd62f97a,
    0x8a65c9ec, 0x14015c4f, 0x63066cd9, 0xfa0f3d63, 0x8d080df5, 0x3b6e20c8, 0x4c69105e, 0xd56041e4, 0xa2677172,
    0x3c03e4d1, 0x4b04d447, 0xd20d85fd, 0xa50ab56b, 0x35b5a8fa, 0x42b2986c, 0xdbbbc9d6, 0xacbcf940, 0x32d86ce3,
    0x45df5c75, 0xdcd60dcf, 0xabd13d59, 0x26d930ac, 0x51de003a, 0xc8d75180, 0xbfd06116, 0x21b4f4b5, 0x56b3c423,
    0xcfba9599, 0xb8bda50f, 0x2802b89e, 0x5f058808, 0xc60cd9b2, 0xb10be924, 0x2f6f7c87, 0x58684c11, 0xc1611dab,
    0xb6662d3d, 0x76dc4190, 0x1db7106,  0x98d220bc, 0xefd5102a, 0x71b18589, 0x6b6b51f,  0x9fbfe4a5, 0xe8b8d433,
    0x7807c9a2, 0xf00f934,  0x9609a88e, 0xe10e9818, 0x7f6a0dbb, 0x86d3d2d,  0x91646c97, 0xe6635c01, 0x6b6b51f4,
    0x1c6c6162, 0x856530d8, 0xf262004e, 0x6c0695ed, 0x1b01a57b, 0x8208f4c1, 0xf50fc457, 0x65b0d9c6, 0x12b7e950,
    0x8bbeb8ea, 0xfcb9887c, 0x62dd1ddf, 0x15da2d49, 0x8cd37cf3, 0xfbd44c65, 0x4db26158, 0x3ab551ce, 0xa3bc0074,
    0xd4bb30e2, 0x4adfa541, 0x3dd895d7, 0xa4d1c46d, 0xd3d6f4fb, 0x4369e96a, 0x346ed9fc, 0xad678846, 0xda60b8d0,
    0x44042d73, 0x33031de5, 0xaa0a4c5f, 0xdd0d7cc9, 0x5005713c, 0x270241aa, 0xbe0b1010, 0xc90c2086, 0x5768b525,
    0x206f85b3, 0xb966d409, 0xce61e49f, 0x5edef90e, 0x29d9c998, 0xb0d09822, 0xc7d7a8b4, 0x59b33d17, 0x2eb40d81,
    0xb7bd5c3b, 0xc0ba6cad, 0xedb88320, 0x9abfb3b6, 0x3b6e20c,  0x74b1d29a, 0xead54739, 0x9dd277af, 0x4db2615,
    0x73dc1683, 0xe3630b12, 0x94643b84, 0xd6d6a3e,  0x7a6a5aa8, 0xe40ecf0b, 0x9309ff9d, 0xa00ae27,  0x7d079eb1,
    0xf00f9344, 0x8708a3d2, 0x1e01f268, 0x6906c2fe, 0xf762575d, 0x806567cb, 0x196c3671, 0x6e6b06e7, 0xfed41b76,
    0x89d32be0, 0x10da7a5a, 0x67dd4acc, 0xf9b9df6f, 0x8ebeeff9, 0x17b7be43, 0x60b08ed5, 0xd6d6a3e8, 0xa1d1937e,
    0x38d8c2c4, 0x4fdff252, 0xd1bb67f1, 0xa6bc5767, 0x3fb506dd, 0x48b2364b, 0xd80d2bda, 0xaf0a1b4c, 0x36034af6,
    0x41047a60, 0xdf60efc3, 0xa867df55, 0x316e8eef, 0x4669be79, 0xcb61b38c, 0xbc66831a, 0x256fd2a0, 0x5268e236,
    0xcc0c7795, 0xbb0b4703, 0x220216b9, 0x5505262f, 0xc5ba3bbe, 0xb2bd0b28, 0x2bb45a92, 0x5cb36a04, 0xc2d7ffa7,
    0xb5d0cf31, 0x2cd99e8b, 0x5bdeae1d, 0x9b64c2b0, 0xec63f226, 0x756aa39c, 0x26d930a,  0x9c0906a9, 0xeb0e363f,
    0x72076785, 0x5005713,  0x95bf4a82, 0xe2b87a14, 0x7bb12bae, 0xcb61b38,  0x92d28e9b, 0xe5d5be0d, 0x7cdcefb7,
    0xbdbdf21,  0x86d3d2d4, 0xf1d4e242, 0x68ddb3f8, 0x1fda836e, 0x81be16cd, 0xf6b9265b, 0x6fb077e1, 0x18b74777,
    0x88085ae6, 0xff0f6a70, 0x66063bca, 0x11010b5c, 0x8f659eff, 0xf862ae69, 0x616bffd3, 0x166ccf45, 0xa00ae278,
    0xd70dd2ee, 0x4e048354, 0x3903b3c2, 0xa7672661, 0xd06016f7, 0x4969474d, 0x3e6e77db, 0xaed16a4a, 0xd9d65adc,
    0x40df0b66, 0x37d83bf0, 0xa9bcae53, 0xdebb9ec5, 0x47b2cf7f, 0x30b5ffe9, 0xbdbdf21c, 0xcabac28a, 0x53b39330,
    0x24b4a3a6, 0xbad03605, 0xcdd70693, 0x54de5729, 0x23d967bf, 0xb3667a2e, 0xc4614ab8, 0x5d681b02, 0x2a6f2b94,
    0xb40bbe37, 0xc30c8ea1, 0x5a05df1b, 0x2d02ef8d};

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
