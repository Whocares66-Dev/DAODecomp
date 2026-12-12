#pragma once
// sizeof 0x174 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include <stddef.h>
struct _SYSTEMTIME;
typedef _SYSTEMTIME SYSTEMTIME;

class Offer
{
  public:
    void MarkStaleIfOlderThanADay(); // 0x00498830
    Offer();                         // 0x00497360
    Offer(const Offer &other);       // 0x00497B90
    Offer(const ECBase::ECString &p1, const ECBase::ECString &p2, const ECBase::ECString &p3, ECBase::ECString *p4,
          const ECBase::ECString &p5, const ECBase::ECString &p6, const ECBase::ECString &p7,
          const ECBase::ECString &p8, const ECBase::ECString &p9, const ECBase::ECString &p10,
          const ECBase::ECString &p11, const ECBase::ECString &p12, const ECBase::ECString &p13,
          const ECBase::ECString &p14, bool bioWare, bool emailUsed, unsigned char p17);         // 0x00498C10
    bool ParseDate(SYSTEMTIME *systemTime);                                                      // 0x00498130
    Offer &operator=(const Offer &other);                                                        // 0x00497DD0
    ~Offer();                                                                                    // 0x00497460

    // Field names follow OfferManager::ParseEntitlementListResponse 0x0049E6D0, which reads each
    // <microContent> element ("id" after "::", "version", "moduleId", "key", "grantDate",
    // "emailUsedForRequest", <downloadUrl>, and <AddInItem BioWare=...> with Title, Description,
    // Rating, Publisher, Size, Image, ReleaseDate, GameVersion) into the constructor 0x00498C10.

    ECBase::ECString contentId;        // +0x0
    ECBase::ECString version;          // +0x1C
    ECBase::ECString downloadUrl;      // +0x38
    int moduleId;                      // +0x54
    ECBase::ECString key;              // +0x58
    ECBase::ECString image;            // +0x74
    ECBase::ECString title;            // +0x90
    ECBase::ECString rating;           // +0xAC
    ECBase::ECString publisher;        // +0xC8
    ECBase::ECString releaseDate;      // +0xE4
    ECBase::ECString description;      // +0x100
    ECBase::ECString grantDate;        // +0x11C
    ECBase::ECString size;             // +0x138
    ECBase::ECString gameVersion;      // +0x154
    bool isBioWare;                    // +0x170
    bool emailUsedForRequest;          // +0x171
    unsigned char flag172;             // +0x172
    unsigned char isOlderThanADay;     // +0x173
};

template <> Offer *ECBase::ECDynArray<Offer>::At(unsigned int index); // 0x00498490
