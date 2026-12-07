#pragma once
#include <stddef.h>
#include "Multithreading/Mutex.h"
#include "ECBase/ECString.h"
#include "ECBase/ECList.h"
#include "ECBase/ECDynArray.h"
#include "Core/ListQueue.h"
#include "Map.h"
#include "StringMap.h"
#include "ECResMan/RimMap.h"
namespace Multithreading { class Task; }
#undef FindResource // windows.h: the member keeps its name

class Resource;
namespace ECBase
{
class ECString;
}

namespace ECResMan
{
class Source;
class ResourceSource;

void GpuRimName(ECBase::ECString *name);         // 0x004CC230
bool IsGpuRimName(const ECBase::ECString *name); // 0x004CC2F0

// The resource manager, a singleton. sizeof 0x13C: Manager() 0x004C7990
// allocates it with `push 0x13C; call 0x413660` and runs the constructor
// 0x004C7880, storing the result in s_manager 0x00C2BE28. No vftable (no RTTI).
// Members are those the constructor builds in place; the gaps between them are
// not proven and stay pad.
class ResMan
{
  public:
    typedef ResourceSource *(__stdcall *SourceMakerFn)(const ECBase::ECString *, int, void *, int, int);

    ResMan();                             // 0x004C7880
    bool Lock(char tryOnly);              // 0x004C5390
    bool Unlock();                        // 0x004C53B0
    void ReleaseResource(Resource *resource); // 0x004C5450
    bool ListNames(void *a0, ECBase::ECString *name, ECBase::ECString *a2, void *a3,
                   ECBase::ECString *filter);                                                          // 0x004C56B0
    bool ResolveFilePath(ECBase::ECString *inOutName);                                                 // 0x004C5950
    void NotifySourceListeners(int event, void *source);                                               // 0x004C57A0
    void LoadRimTextures();                                                                            // 0x004C5AB0
    Source *MakeSource(ResMan *owner, int key, int c, int d, int e);                                   // 0x004C5BA0
    ResourceSource *MakeSource(ECBase::ECString *path, unsigned int kind, int priority, int d, int e); // 0x004C5BA0
    Resource *FindResource(const ECBase::ECString &name, int type, Multithreading::Task *arg3,
                           bool wait); // 0x004C5C80
    Resource *ReturnZero_16(void *name, void *list, int flag,
                            int zero);                                                                    // 0x006D27D0
    bool HasResource(const ECBase::ECString &name);                                                       // 0x004C5E40
    int GetRimLoadState(ECBase::ECString *name);                                                                      // 0x004C5FA0
    bool LoadRim(ECBase::ECString *name, bool async, Multithreading::Task *a, void *b, int offsetOverride, int c, int d); // 0x004C8550
    int GetRimSize(ECBase::ECString *name, bool zeroIfMissing);                                                       // 0x004C6090
    void SetRimState(ECBase::ECString *name, int state);                                                              // 0x004C6180
    bool IsRimRegistered(ECBase::ECString *name);                                                                     // 0x004C6270
    void UnindexSourceByType(ResourceSource *source);                                                     // 0x004C6330
    bool SweepClosedSources(bool flag);                                                                   // 0x004C6490
    void UnregisterRimsOfSource(void *source);                                                            // 0x004C65F0
    bool RegisterSourceMaker(unsigned int kind, void *maker);                                             // 0x004C6880
    bool ReleaseSourceRef(ResourceSource *source);                                                        // 0x004C7A10
    void IndexSourceByType(ResourceSource *source);                                                       // 0x004C7C50
    bool AddSource(const ECBase::ECString *name, unsigned int key, int priority, void *skip, ResourceSource **out,
                   int flags, int baseArg);             // 0x004C7EA0
    bool ReleaseSource(const ECBase::ECString &source); // 0x004C80F0
    bool FinishRimLoad(void *source, Multithreading::Task * a, int b);     // 0x004C8190
    bool ReleaseRim(const ECBase::ECString &name);      // 0x004C8330
    bool RegisterRim(ResourceSource *source, const ECBase::ECString *name, int priority,
                     unsigned int flag); // 0x004C7B00
    ECBase::ECDynArray<ECBase::ECString> *RescanDirectorySources(
        ECBase::ECDynArray<ECBase::ECString> *names);         // 0x004C6920
    void NotifyResourceChanged(const ECBase::ECString *name); // 0x00455850 (folded Stub::NoOp_4)

    int sweepSuspendCount;                        // +0x00: zeroed first in the constructor (0x004C78B2 mov
                                                  // [esi],ebx)
    Core::ListQueue<ResourceSource *> sourceList; // +0x04: constructor 0x004C5C60 called with ecx = this+4
                                                  // (0x004C78AF)
    StringMap<Core::ListQueue<ResourceSource *> *, ECBase::ECString>
        typeMap;                                      // +0x14: constructor 0x005CB3F0 with ecx = this+0x14
                                                      // (0x004C78BA); HasResource 0x004C5ECC finds in it
    Multithreading::Mutex lockMutex;                  // +0x5C: constructor 0x004CB280
                                                      // (0x004C78C9); Lock 0x004C5390 locks it
    Map<unsigned int, SourceMakerFn> makerMap;        // +0x7C: std::map head (_Buynode 0x0051F0D0, head +4, size +8 =
                                                      // 0, +0x10 = 0), 0x004C78D6..0x004C7900
    RimMap rimMap;                                    // +0x90: ECResMan::RimMap, constructor 0x004C77F0 with ecx =
                                                      // this+0x90 (0x004C792E); 0x58 is the distance to rimMutex at
                                                      // +0xE8
    Multithreading::Mutex rimMutex;                   // +0xE8: constructor 0x004CB280 (0x004C794C);
                                                      // GetRimLoadState 0x004C5FF2 locks it
    ECBase::ECDynArray<ECBase::ECString> *sourcesOut; // +0x108: zeroed at 0x004C795F; RescanDirectorySources
                                                      // 0x004C6965 tests it
    Multithreading::Mutex mutex;                      // +0x10C: constructor 0x004CB280 (0x004C7965);
                                                      // RescanDirectorySources 0x004C6948
    ECBase::ECDynArray<void(__stdcall *)(int, void *)> dynArray; // +0x12C: ECBase::ECDynArray<?>(0), constructor
                                                                 // 0x005D27A0 (0x004C7976); ends at 0x13C
};

ResMan *Manager(); // 0x004C7990: creates the singleton on first use
} // namespace ECResMan
typedef char ResMan_size[sizeof(ECResMan::ResMan) == 0x13C ? 1 : -1];
typedef char ResMan_off[(offsetof(ECResMan::ResMan, rimMutex) == 0xE8 && offsetof(ECResMan::ResMan, mutex) == 0x10C &&
                         offsetof(ECResMan::ResMan, lockMutex) == 0x5C)
                            ? 1
                            : -1];

// Free functions defined in ResMan.cpp, declared here once for all users.
namespace ECBase
{
class ECString;
} // namespace ECBase

namespace ECResMan
{
bool IsValidResourceName(const ::ECBase::ECString &, bool);
} // namespace ECResMan
