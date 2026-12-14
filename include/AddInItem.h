#pragma once
#include <string.h>
#include <stdlib.h>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "PrereqItem.h"

class TiXmlAttribute;
class TiXmlElement;

// An offer from the online store (Offers.xml), 0x1D0 bytes
// (OfferManager::LoadOffers 0x004A3F79 add ebx,0x1d0). Its strings are the
// engine's pool strings: the constructor 0x00485EF0 builds each with
// ECString(const char*) 0x004C4140, the destructor 0x004844D0 frees each with
// the pool string's destructor 0x004C0DB0. The arrays are ECDynArrays
// (ECDynArray<PrereqItem>::ECDynArray(unsigned) 0x00485550, operator=
// 0x0049C7E0).
class AddInItem
{
  public:
    ECBase::ECString title;             // +0x000 Title
    ECBase::ECString description;       // +0x01C Description
    ECBase::ECString uid;               // +0x038 UID
    ECBase::ECString extendedModuleUid; // +0x054 ExtendedModuleUID (or ExtendedModuleName)
    ECBase::ECString version;           // +0x070 Version
    ECBase::ECString gameVersion;       // +0x08C GameVersion
    ECBase::ECString releaseDate;       // +0x0A8 ReleaseDate
    ECBase::ECString rating;            // +0x0C4 Rating
    ECBase::ECString ratingDescription; // +0x0E0 RatingDescription
    ECBase::ECString url;               // +0x0FC URL
    ECBase::ECString image;             // +0x118 Image
    int presentationFlags;              // +0x134 Presentation flags
    int offerType;                      // +0x138 Type
    int priority;                       // +0x13C Priority
    unsigned char flag140;
    bool isBioWare; // +0x141 BioWare
    int price;      // +0x144 Price
    int value148;
    ECBase::ECString w14c;
    ECBase::ECString publisher; // +0x168 Publisher
    ECBase::ECString fileSize;  // +0x184 Size
    int itemFlags;
    bool hasBeenSeen; // +0x1A4 DetailsViewed, passed directly to Attribute<bool>::Set
    unsigned char coreMounted, moduleMounted, offerSourceMounted;
    bool isGameVersionCompatible; // +0x1A8 the game version check's result
    int textureQuality;
    ECBase::ECDynArray<PrereqItem> prerequisites; // +0x1B0 PrereqList
    ECBase::ECDynArray<PRCItem> prcItems;         // +0x1C0 PRCList

    ~AddInItem();                                       // 0x004844D0
    AddInItem();                                        // 0x00485EF0
    AddInItem(const AddInItem &other);                  // 0x0049D330
    bool HasFlag(unsigned int mask) const;              // 0x00497560
    bool CheckGameVersion();                            // 0x00497570
    bool IsComplete();                                  // 0x00498D90
    AddInItem &operator=(const AddInItem &other);       // 0x0049CDA0
    void ParsePRCItem(const TiXmlAttribute *attribute); // 0x0049E130
    void ParsePrereqItem(const TiXmlAttribute *attribute,
                         const TiXmlElement *element); // 0x0049E290
    bool ParseOfferFields(const TiXmlElement *root);   // 0x004A0010
    bool ParseXml(const TiXmlElement *element);        // 0x004A1080
    static wchar_t *s_trimChars;
};
