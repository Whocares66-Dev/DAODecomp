#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "PrereqItem.h"

// An add-in's entry as read from an XML file (constructors 0x005F3240, copy
// 0x005F2A90): 23 pool strings, a block of scalar fields at +0x16C..+0x184 and
// the prerequisites array (ECDynArray<PrereqItem>, 0x00485550 / 0x0049CCE0);
// 0x2C4 bytes.
struct AddInXmlEntry
{
    // The AddInItem element's attributes and child elements
    // (AddInsManager::LoadAddIns, ParseAddInItem 0x005F65C0).
    ECBase::ECString uid;               // +0x000 UID
    ECBase::ECString extendedModuleUid; // +0x01C ExtendedModuleUID (or ExtendedModuleName, ModuleName)
    ECBase::ECString title;             // +0x038 Title
    ECBase::ECString description;       // +0x054 Description
    ECBase::ECString image;             // +0x070 Image
    ECBase::ECString rating;            // +0x08C Rating
    ECBase::ECString ratingDescription; // +0x0A8 RatingDescription
    ECBase::ECString url;               // +0x0C4 URL
    ECBase::ECString releaseDate;       // +0x0E0 ReleaseDate
    ECBase::ECString version;           // +0x0FC Version
    ECBase::ECString gameVersion;       // +0x118 GameVersion
    ECBase::ECString publisher;         // +0x134 Publisher
    ECBase::ECString type;              // +0x150 Type
    int addInType;
    int priority;
    int reserved174;
    bool isBioWare;
    bool enabled;
    bool requiresAuthorization;
    unsigned char pad17B;
    int addInState;
    int xmlFormat;
    ECBase::ECString titleEnUs;   // +0x184 the Title element's localized children: en-us, then
    ECBase::ECString titleFrFr;   //   fr-fr
    ECBase::ECString titleItIt;   //   it-it
    ECBase::ECString titleDeDe;   //   de-de
    ECBase::ECString titleEsEs;   //   es-es
    ECBase::ECString titlePlPl;   //   pl-pl
    ECBase::ECString titleRuRu;   //   ru-ru
    ECBase::ECString titlePseudo; //   pseudo
    ECBase::ECString titleCsCz;   //   cs-cz
    ECBase::ECString titleHuHu;   //   hu-hu
    ECBase::ECDynArray<PrereqItem> prereqs;
    unsigned int titleStrref;
    unsigned int descriptionStrref;
    unsigned int ratingStrref;
    unsigned int ratingDescriptionStrref;
    unsigned int urlStrref;
    unsigned int publisherStrref;
    AddInXmlEntry();                                      // 0x005F3240
    AddInXmlEntry(const AddInXmlEntry &other);            // 0x005F2A90
    ~AddInXmlEntry();                                     // 0x005F1FC0
    AddInXmlEntry &operator=(const AddInXmlEntry &other); // 0x005F26E0
};
