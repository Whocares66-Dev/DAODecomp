#pragma once
// Fesl::TitleParametersImpl: the FESL configuration/parameters singleton (pointer
// at 0x00C1DA08; factory 0x0042E130 allocates 0x274 bytes and constructs via
// 0x00429830; destructor 0x00429940; dump 0x004299C0 is called with "Logging
// TitleParametersImpl."). No RTTI in the exe; vftable 0x00AE40E8 has 16 slots
// (non-const/const accessor pairs for the embedded parameter subobjects, slot
// 14 for the subobject at +0x1D8, and slot 15 scalar deleting destructor
// 0x0042E1A0). Method names are inferred from the subobject dump headers
// printed by 0x004299C0 and its callees.
#include "Fesl/TitleParameters.h"
#include "Fesl/TitleInfoImpl.h"
#include "Fesl/ServerInfoImpl.h"
#include "Fesl/FrameworkParametersImpl.h"
#include "Fesl/ServiceRegistrar.h"
#include "Fesl/AchievementManagerParametersImpl.h"
#include "Fesl/AssociationManagerParametersImpl.h"
#include "Fesl/ClubManagerParametersImpl.h"
#include "Fesl/GameManagerParametersImpl.h"
#include "Fesl/AllocatorImpl.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
namespace Fesl { class FrameworkParameters; }

namespace Fesl
{

class TitleParametersImpl : public TitleParameters
{
  public:
    TitleParametersImpl(); // 0x00429830

    virtual void *GetTitleInfo() // slot 0, 0x006EF100 (returns +0x004)
    {
        return &titleInfo;
    }
    virtual const Fesl::TitleInfoImpl *GetTitleInfo() const // slot 1, 0x006EF100 (returns +0x004)
    {
        return &titleInfo;
    }
    virtual Fesl::ServerInfoImpl *GetServerInfo();            // slot 2, 0x004298D0 (returns +0x088)
    virtual const void *GetServerInfo() const // slot 3, 0x004298D0 (returns +0x088)
    {
        return &serverInfo;
    }
    virtual Fesl::FrameworkParameters *GetFrameworkParameters();            // slot 4, 0x004298E0 (returns +0x1A4)
    virtual const void *GetFrameworkParameters() const // slot 5, 0x004298E0 (returns +0x1A4)
    {
        return &frameworkParameters;
    }
    virtual void *GetAchievementManagerParameters();            // slot 6, 0x004298F0 (returns +0x1EC)
    virtual const void *GetAchievementManagerParameters() const // slot 7, 0x004298F0 (returns +0x1EC)
    {
        return &achievementManagerParameters;
    }
    virtual void *GetAssociationManagerParameters();            // slot 8, 0x00429900 (returns +0x1F8)
    virtual const void *GetAssociationManagerParameters() const // slot 9, 0x00429900 (returns +0x1F8)
    {
        return &associationManagerParameters;
    }
    virtual void *GetClubManagerParameters();            // slot 10, 0x00429910 (returns +0x204)
    virtual const void *GetClubManagerParameters() const // slot 11, 0x00429910 (returns +0x204)
    {
        return &clubManagerParameters;
    }
    virtual void *GetGameManagerParameters();            // slot 12, 0x00429920 (returns +0x21C)
    virtual const void *GetGameManagerParameters() const // slot 13, 0x00429920 (returns +0x21C)
    {
        return &gameManagerParameters;
    }
    virtual void *GetSubobject1D8(); // slot 14, 0x00429930 (returns +0x1D8)

    void Init(const char *sku, const char *version, const char *clientString, int port, int environment); // 0x0042E1F0
    void Dump(const char *name);                                                                          // 0x004299C0

    // The deleting destructor (0x0042E1A0) frees through the FESL allocator.
    static __forceinline void operator delete(void *memory)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->vf08_Free(memory, 0);
        else
            free(memory);
    }

    TitleInfoImpl titleInfo;                                       // +0x004
    ServerInfoImpl serverInfo;                                     // +0x088
    FrameworkParametersImpl frameworkParameters;                   // +0x1A4
    ServiceRegistrar registrar;                                    // +0x1D8
    AchievementManagerParametersImpl achievementManagerParameters; // +0x1EC
    AssociationManagerParametersImpl associationManagerParameters; // +0x1F8
    ClubManagerParametersImpl clubManagerParameters;               // +0x204
    GameManagerParametersImpl gameManagerParameters;               // +0x21C
};

typedef char Fesl__TitleParameters_off_titleInfo[offsetof(TitleParametersImpl, titleInfo) == 0x4 ? 1 : -1];
typedef char Fesl__TitleParameters_off_serverInfo[offsetof(TitleParametersImpl, serverInfo) == 0x88 ? 1 : -1];
typedef char
    Fesl__TitleParameters_off_frameworkParameters[offsetof(TitleParametersImpl, frameworkParameters) == 0x1A4 ? 1 : -1];
typedef char Fesl__TitleParameters_off_unk1D8[offsetof(TitleParametersImpl, registrar) == 0x1D8 ? 1 : -1];
typedef char Fesl__TitleParameters_off_achievementManagerParameters
    [offsetof(TitleParametersImpl, achievementManagerParameters) == 0x1EC ? 1 : -1];
typedef char Fesl__TitleParameters_off_associationManagerParameters
    [offsetof(TitleParametersImpl, associationManagerParameters) == 0x1F8 ? 1 : -1];
typedef char
    Fesl__TitleParameters_off_clubManagerParameters[offsetof(TitleParametersImpl, clubManagerParameters) == 0x204 ? 1
                                                                                                                  : -1];
typedef char
    Fesl__TitleParameters_off_gameManagerParameters[offsetof(TitleParametersImpl, gameManagerParameters) == 0x21C ? 1
                                                                                                                  : -1];
typedef char Fesl__TitleParameters_size[sizeof(TitleParametersImpl) == 0x274 ? 1 : -1];

} // namespace Fesl

// The title parameters the library was initialized with (0x004310B0).
extern Fesl::TitleParametersImpl *DAT_00C1DA08;
