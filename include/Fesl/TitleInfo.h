#pragma once
// Fesl::TitleInfo: embedded at +0x004 of Fesl::TitleParameters (constructed in 0x00429830; dumped by 0x004240E0
// with header "  TitleInfo:\n"). Size 0x84 (next subobject ServerInfo begins at +0x088 in TitleParameters).
// No RTTI in the exe; vftable 0x00AE3310 has 21 slots (10 setter/getter pairs + scalar deleting destructor).
// Field and method names come from the dump format strings in 0x004240E0.
#include <stddef.h>
#include "Fesl/FeslUnknown_0041CB90.h"

namespace Fesl {

class TitleInfo : public FeslUnknown_0041CB90 {
public:
    virtual void SetClientVersion(const char* value);                   // slot 0, 0x00423D40 (copies up to 0x10 into +0x68)
    virtual const char* GetClientVersion() const;                       // slot 1, 0x00439320 (returns +0x68)
    virtual void SetSKU(const char* value);                             // slot 2, 0x00423D60 (copies up to 0x20 into +0x10)
    virtual const char* GetSKU() const;                                 // slot 3, 0x00818630 (returns +0x10)
    virtual void SetPlatformOverride(int value);                        // slot 4, 0x0041CD70 (sets +0x08)
    virtual int GetPlatformOverride() const;                            // slot 5, 0x007B51E0 (returns +0x08)
    virtual void SetXb360TitleId(unsigned int value);                   // slot 6, 0x00837BF0 (sets +0x04)
    virtual unsigned int GetXb360TitleId() const;                       // slot 7, 0x00A222A0 (returns +0x04)
    virtual void SetUnk38(const char* value);                           // slot 8, 0x00423E00 (copies up to 0x20 into +0x38)
    virtual const char* GetUnk38() const;                               // slot 9, 0x00423DF0 (returns +0x38)
    virtual void SetPS3SPID(const char* value);                         // slot 10, 0x00423DD0 (copies up to 0x08 into +0x30)
    virtual const char* GetPS3SPID() const;                             // slot 11, 0x0050FC90 (returns +0x30)
    virtual void SetPS3TitleId(const char* value);                      // slot 12, 0x00423D80 (copies up to 0x10 into +0x58)
    // slot 13, ICF-folded at 0x00523570 (returns +0x58)
    virtual const char* GetPS3TitleId() const;
    virtual void SetPS3CommunicationId(const char* value);              // slot 14, 0x00423DB0 (copies up to 0x0A into +0x78)
    virtual const char* GetPS3CommunicationId() const;                  // slot 15, 0x00423DA0 (returns +0x78)
    virtual void SetPS3ContentMinimumAge(int value);                    // slot 16, 0x00423ED0 (sets +0x0C)
    // slot 17, ICF-folded at 0x0053CC40 (returns +0x0C)
    virtual int GetPS3ContentMinimumAge() const;
    virtual void SetXb360MultiSessionsCheck(bool value);                // slot 18, 0x00423E20 (sets +0x82)
    virtual bool GetXb360MultiSessionsCheck() const;                    // slot 19, 0x00423E30 (returns +0x82)
    virtual ~TitleInfo();                                               // slot 20, 0x0041CB90 (scalar deleting)

    void Dump() const;                                                  // 0x004240E0

    unsigned int xb360TitleId;                                          // +0x04
    int platformOverride;                                               // +0x08
    int ps3ContentMinimumAge;                                           // +0x0C
    char sku[0x20];                                                     // +0x10
    char ps3Spid[0x08];                                                 // +0x30
    char unk38[0x20];                                                   // +0x38
    char ps3TitleId[0x10];                                              // +0x58
    char clientVersion[0x10];                                           // +0x68
    char ps3CommunicationId[0x0A];                                      // +0x78
    bool xb360MultiSessionsCheck;                                       // +0x82
    char pad83;                                                         // +0x83
};

typedef char Fesl__TitleInfo_off_sku[offsetof(TitleInfo, sku) == 0x10 ? 1 : -1];
typedef char Fesl__TitleInfo_off_ps3Spid[offsetof(TitleInfo, ps3Spid) == 0x30 ? 1 : -1];
typedef char Fesl__TitleInfo_off_unk38[offsetof(TitleInfo, unk38) == 0x38 ? 1 : -1];
typedef char Fesl__TitleInfo_off_ps3TitleId[offsetof(TitleInfo, ps3TitleId) == 0x58 ? 1 : -1];
typedef char Fesl__TitleInfo_off_clientVersion[offsetof(TitleInfo, clientVersion) == 0x68 ? 1 : -1];
typedef char Fesl__TitleInfo_off_ps3CommunicationId[offsetof(TitleInfo, ps3CommunicationId) == 0x78 ? 1 : -1];
typedef char Fesl__TitleInfo_off_xb360MultiSessionsCheck[offsetof(TitleInfo, xb360MultiSessionsCheck) == 0x82 ? 1 : -1];
typedef char Fesl__TitleInfo_size[sizeof(TitleInfo) == 0x84 ? 1 : -1];

}
