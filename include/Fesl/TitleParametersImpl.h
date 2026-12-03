#pragma once
// Fesl::TitleParametersImpl: the FESL configuration/parameters singleton (pointer
// at 0x00C1DA08; factory 0x0042E130 allocates 0x274 bytes and constructs via
// 0x00429830; destructor 0x00429940; dump 0x004299C0 is called with "Logging
// TitleParametersImpl."). No RTTI in the exe; vftable 0x00AE40E8 has 16 slots
// (non-const/const accessor pairs for the embedded parameter subobjects, slot
// 14 for the subobject at +0x1D8, and slot 15 scalar deleting destructor
// 0x0042E1A0). Method names are inferred from the subobject dump headers
// printed by 0x004299C0 and its callees.
#include <stddef.h>

namespace Fesl
{

class TitleParametersImpl
{
  public:
    TitleParametersImpl(); // 0x00429830

    virtual void *GetTitleInfo();                                // slot 0, 0x006EF100 (returns +0x004)
    virtual const void *GetTitleInfo() const;                    // slot 1, 0x006EF100 (returns +0x004)
    virtual void *GetServerInfo();                               // slot 2, 0x004298D0 (returns +0x088)
    virtual const void *GetServerInfo() const;                   // slot 3, 0x004298D0 (returns +0x088)
    virtual void *GetFrameworkParameters();                      // slot 4, 0x004298E0 (returns +0x1A4)
    virtual const void *GetFrameworkParameters() const;          // slot 5, 0x004298E0 (returns +0x1A4)
    virtual void *GetAchievementManagerParameters();             // slot 6, 0x004298F0 (returns +0x1EC)
    virtual const void *GetAchievementManagerParameters() const; // slot 7, 0x004298F0 (returns +0x1EC)
    virtual void *GetAssociationManagerParameters();             // slot 8, 0x00429900 (returns +0x1F8)
    virtual const void *GetAssociationManagerParameters() const; // slot 9, 0x00429900 (returns +0x1F8)
    virtual void *GetClubManagerParameters();                    // slot 10, 0x00429910 (returns +0x204)
    virtual const void *GetClubManagerParameters() const;        // slot 11, 0x00429910 (returns +0x204)
    virtual void *GetGameManagerParameters();                    // slot 12, 0x00429920 (returns +0x21C)
    virtual const void *GetGameManagerParameters() const;        // slot 13, 0x00429920 (returns +0x21C)
    virtual void *GetSubobject1D8();                             // slot 14, 0x00429930 (returns +0x1D8)
    virtual ~TitleParametersImpl();                                  // slot 15, 0x0042E1A0 (scalar deleting; body
                                                                 // 0x00429940)

    void Dump(const char *name); // 0x004299C0

    char titleInfo[0x84];                    // +0x004 (vftable 0x00AE3310, "TitleInfo")
    char serverInfo[0x11C];                  // +0x088 (vftable 0x00AE3368, "ServerInfo")
    char frameworkParameters[0x20];          // +0x1A4 (vftable 0x00AE33B8,
                                             // "FrameworkParameters")
    char unk1C4[0x14];                       // +0x1C4 (vftable 0x00AE19D0)
    char unk1D8[0x14];                       // +0x1D8 (vftable 0x00AE35FC)
    char achievementManagerParameters[0x0C]; // +0x1EC (vftable 0x00AE3400,
                                             // "AchievementManagerParameters")
    char associationManagerParameters[0x0C]; // +0x1F8 (vftable 0x00AE3410,
                                             // "AssociationManagerParameters")
    char clubManagerParameters[0x18];        // +0x204 (vftable 0x00AE226C,
                                             // "ClubManagerParameters")
    char gameManagerParameters[0x58];        // +0x21C (vftable 0x00AE3428,
                                             // "GameManagerParameters")
};

typedef char Fesl__TitleParameters_off_titleInfo[offsetof(TitleParametersImpl, titleInfo) == 0x4 ? 1 : -1];
typedef char Fesl__TitleParameters_off_serverInfo[offsetof(TitleParametersImpl, serverInfo) == 0x88 ? 1 : -1];
typedef char
    Fesl__TitleParameters_off_frameworkParameters[offsetof(TitleParametersImpl, frameworkParameters) == 0x1A4 ? 1 : -1];
typedef char Fesl__TitleParameters_off_unk1C4[offsetof(TitleParametersImpl, unk1C4) == 0x1C4 ? 1 : -1];
typedef char Fesl__TitleParameters_off_unk1D8[offsetof(TitleParametersImpl, unk1D8) == 0x1D8 ? 1 : -1];
typedef char Fesl__TitleParameters_off_achievementManagerParameters
    [offsetof(TitleParametersImpl, achievementManagerParameters) == 0x1EC ? 1 : -1];
typedef char Fesl__TitleParameters_off_associationManagerParameters
    [offsetof(TitleParametersImpl, associationManagerParameters) == 0x1F8 ? 1 : -1];
typedef char
    Fesl__TitleParameters_off_clubManagerParameters[offsetof(TitleParametersImpl, clubManagerParameters) == 0x204 ? 1 : -1];
typedef char
    Fesl__TitleParameters_off_gameManagerParameters[offsetof(TitleParametersImpl, gameManagerParameters) == 0x21C ? 1 : -1];
typedef char Fesl__TitleParameters_size[sizeof(TitleParametersImpl) == 0x274 ? 1 : -1];

} // namespace Fesl
