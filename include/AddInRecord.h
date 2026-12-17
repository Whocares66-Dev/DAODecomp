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
    AddInRecord(); // 0x00486170
    // The strings come from the AddInItem element's attributes and child
    // elements (AddInsManager::LoadAddIns, ToAddInRecord 0x005F3AB0).
    ECBase::ECString extendedModuleUid; // +0x000 ExtendedModuleUID (or ExtendedModuleName, ModuleName)
    ECBase::ECString uid;               // +0x01C UID
    ECBase::ECString title;             // +0x038 Title
    ECBase::ECString description;       // +0x054 Description
    ECBase::ECString image;             // +0x070 Image
    ECBase::ECString rating;            // +0x08C Rating
    ECBase::ECString ratingDescription; // +0x0A8 RatingDescription
    ECBase::ECString url;               // +0x0C4 URL
    ECBase::ECString releaseDate;       // +0x0E0 ReleaseDate
    ECBase::ECString version;           // +0x0FC Version
    ECBase::ECString gameVersion;       // +0x118 GameVersion: the game version it needs
    ECBase::ECString publisher;         // +0x134 Publisher
    int addInType;
    int sortKey; // +0x154
    int reserved158;
    // The flags are bools: PRCInstalledContent::PRCInstalledContent 0x004ACB90
    // stores +0x15C, +0x15D and +0x177 into bool attributes and passes +0x15E,
    // +0x15F, +0x160 and +0x174 to Attribute<bool>::Set as they are.
    bool isBioWare;                 // +0x15C BioWare content
    bool enabled;                   // +0x15D
    bool requiresAuthorization;     // +0x15E
    bool authorized;                // +0x15F
    bool hadAuthenticationFailures; // +0x160
    int moduleMountCount; // +0x164 MountResources 0x005EF460: counts the mounts of the module folders (mounted at 1,
                          // released at 0); LoadAddIns 0x005FA760 carries it over a reload
    int rootSourceMountCount;
    unsigned char changed; // +0x16C set when Enable/Disable change the enabled state
    int addInState;
    bool detailsViewed;           // +0x174 SaveprofileContentShown
    unsigned char coreMounted;    // +0x175
    unsigned char moduleMounted;  // +0x176
    bool isGameVersionCompatible; // +0x177 the game version check's result
    int textureQuality;           // +0x178 SetTextureQualitySources 0x005EE270: the mounted texture folders' quality (1
                                  // medium, 2 high), 0 when none are mounted
    ECBase::ECString titleEnUs;   // +0x17C the localized titles: en-us (the default), then
    ECBase::ECString titleFrFr;   //   fr-fr
    ECBase::ECString titleItIt;   //   it-it
    ECBase::ECString titleDeDe;   //   de-de
    ECBase::ECString titleEsEs;   //   es-es
    ECBase::ECString titlePlPl;   //   pl-pl
    ECBase::ECString titleRuRu;   //   ru-ru
    ECBase::ECString titlePseudo; //   pseudo
    ECBase::ECString titleCsCz;   //   cs-cz
    ECBase::ECString titleHuHu;   //   hu-hu
    ECBase::ECDynArray<PrereqItem> prerequisites;    // +0x294 PrereqList
    bool operator==(const AddInRecord &other) const; // 0x005ECA90
    void CheckGameVersion();                         // 0x005EDDE0
    ECBase::ECString *GetLocalizedText();            // 0x005EDEE0
};

// LoadAddIns sorts by the same key through AddInRecordPriorityLess::operator() (0x005F2170).
inline bool __stdcall operator<(AddInRecord a, AddInRecord b)
{
    return a.sortKey < b.sortKey;
}
