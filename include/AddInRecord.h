#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "PrereqItem.h"

// An installed add-in (Addins.xml), 0x2A4 bytes (AddInsManager::LoadAddIns
// 0x005FAA07 add ebx,0x2a4), no bases or virtual slots. Its strings are the
// engine's pool strings: the constructor 0x00486170 builds each with the pool
// string's default constructor 0x004C0D90. The prerequisites are an
// ECDynArray<PrereqItem> (0x00485550).
class AddInRecord
{
  public:
    AddInRecord();        // 0x00486170
    ECBase::ECString w00; // +0x000
    ECBase::ECString uid; // +0x01C the UID
    ECBase::ECString w38;
    ECBase::ECString w54;
    ECBase::ECString w70;
    ECBase::ECString w8c;
    ECBase::ECString wa8;
    ECBase::ECString wc4;
    ECBase::ECString we0;
    ECBase::ECString wfc;
    ECBase::ECString w118; // +0x118 the game version it needs
    ECBase::ECString w134;
    int addInType;
    int sortKey; // +0x154
    int reserved158;
    // The flags are bools: PRCInstalledContent::PRCInstalledContent 0x004ACB90
    // stores +0x15C, +0x15D and +0x177 into bool attributes and passes +0x15E,
    // +0x15F, +0x160 and +0x174 to Attribute<bool>::Set as they are.
    bool b15c;                  // +0x15C BioWare content
    bool enabled;               // +0x15D
    bool requiresAuthorization; // +0x15E requires authorization
    bool authorized;            // +0x15F authorized
    bool b160;                  // +0x160 had authentication failures
    int i164;
    int rootSourceMountCount;
    unsigned char b16c;
    int addInState;
    bool b174; // +0x174 details viewed
    unsigned char coreMounted;
    unsigned char moduleMounted;
    bool b177; // +0x177 the game version check's result
    int i178;
    ECBase::ECString w17c;                           // +0x17C the localized texts: default, then
    ECBase::ECString w198;                           //   fr-fr
    ECBase::ECString w1b4;                           //   it-it
    ECBase::ECString w1d0;                           //   de-de
    ECBase::ECString w1ec;                           //   es-es
    ECBase::ECString w208;                           //   pl-pl
    ECBase::ECString w224;                           //   ru-ru
    ECBase::ECString w240;                           //   pseudo
    ECBase::ECString w25c;                           //   cs-cz
    ECBase::ECString w278;                           //   hu-hu
    ECBase::ECDynArray<PrereqItem> v294;             // +0x294
    bool operator==(const AddInRecord &other) const; // 0x005ECA90
    void CheckGameVersion();                         // 0x005EDDE0
    ECBase::ECString *GetLocalizedText();            // 0x005EDEE0
};

// LoadAddIns sorts by the same key through AddInRecordPriorityLess::operator() (0x005F2170).
inline bool __stdcall operator<(AddInRecord a, AddInRecord b)
{
    return a.sortKey < b.sortKey;
}
