#pragma once
// sizeof 0x174 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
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
          const ECBase::ECString &p14, unsigned char p15, unsigned char p16, unsigned char p17); // 0x00498C10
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
    unsigned char isBioWare;           // +0x170
    unsigned char emailUsedForRequest; // +0x171
    unsigned char flag172;             // +0x172
    unsigned char isOlderThanADay;     // +0x173
};
typedef char Offer_off_contentId[offsetof(Offer, contentId) == 0x0 ? 1 : -1];
typedef char Offer_off_version[offsetof(Offer, version) == 0x1C ? 1 : -1];
typedef char Offer_off_downloadUrl[offsetof(Offer, downloadUrl) == 0x38 ? 1 : -1];
typedef char Offer_off_moduleId[offsetof(Offer, moduleId) == 0x54 ? 1 : -1];
typedef char Offer_off_key[offsetof(Offer, key) == 0x58 ? 1 : -1];
typedef char Offer_off_image[offsetof(Offer, image) == 0x74 ? 1 : -1];
typedef char Offer_off_title[offsetof(Offer, title) == 0x90 ? 1 : -1];
typedef char Offer_off_rating[offsetof(Offer, rating) == 0xAC ? 1 : -1];
typedef char Offer_off_publisher[offsetof(Offer, publisher) == 0xC8 ? 1 : -1];
typedef char Offer_off_releaseDate[offsetof(Offer, releaseDate) == 0xE4 ? 1 : -1];
typedef char Offer_off_description[offsetof(Offer, description) == 0x100 ? 1 : -1];
typedef char Offer_off_grantDate[offsetof(Offer, grantDate) == 0x11C ? 1 : -1];
typedef char Offer_off_size[offsetof(Offer, size) == 0x138 ? 1 : -1];
typedef char Offer_off_gameVersion[offsetof(Offer, gameVersion) == 0x154 ? 1 : -1];
typedef char Offer_off_isBioWare[offsetof(Offer, isBioWare) == 0x170 ? 1 : -1];
typedef char Offer_off_emailUsedForRequest[offsetof(Offer, emailUsedForRequest) == 0x171 ? 1 : -1];
typedef char Offer_off_flag172[offsetof(Offer, flag172) == 0x172 ? 1 : -1];
typedef char Offer_off_isOlderThanADay[offsetof(Offer, isOlderThanADay) == 0x173 ? 1 : -1];
typedef char Offer_size[sizeof(Offer) == 0x174 ? 1 : -1];
