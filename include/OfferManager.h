#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "AddInItem.h"
#include <string>
#include <vector>
#include <stddef.h>
class DADM;
class Offer;
class TiXmlElement;
struct OnlineRec24;
namespace ECBase
{
class ECString;
}

class OfferManager
{
  public:
    bool AddOfferSource(const ECBase::ECString *a, const ECBase::ECString *b, int priority,
                        bool withSubfolders); // 0x00497670
    void ApplyTextureQuality(int quality);    // 0x00498DC0
    void BuildPresentationLists();            // 0x0049E4C0
    void ClearAddInItems();                   // 0x004A2850
    void ClearContentLists();                 // 0x0049B870
    void ClearOffers();                       // 0x0049FAC0
    void ClearSecondOffers();                 // 0x0049FAB0
    void DecodeObfuscatedString(ECBase::ECString *key,
                                ECBase::ECString *s); // 0x004988B0
    void GetAddInUidsForModule(const ECBase::ECString *moduleName, bool stripSpaces,
                               std::vector<ECBase::ECString> *outNames); // 0x0049F830
    bool GetDecodedOfferTextById(int offerId,
                                 ECBase::ECString *out);               // 0x0049B7B0
    ECBase::ECDynArray<Offer> *GetOfferList();                         // 0x00497B60
    ECBase::ECDynArray<AddInItem> *GetAddInItems();                    // 0x004621C0 (Stub::GetDword_0x0 / &addIns0)
    ECBase::ECDynArray<AddInItem *> *GetU30();                         // 0x0050FC90 (Stub::GetAddress_0x30 / &u30)
    static ECBase::ECString GetOfferXmlText(TiXmlElement *xmlElement); // 0x0049B420
    void HandlePurchaseResponse(ECBase::ECString *response);           // 0x004A18D0
    struct OfferStringArg
    {
        const ECBase::ECString *value;
    };
    void HandleWalletResponse(ECBase::ECString *responseText); // 0x0049B5B0
    static bool __fastcall HasOffer(DADM *dadm, OfferStringArg region,
                                    OfferStringArg name);              // 0x004A5F10
    OfferManager();                                                    // 0x004A48C0
    void ProcessResponses(ECBase::ECDynArray<OnlineRec24> *responses); // 0x004A1EB0
    void ReloadOffers();                                               // 0x004A48A0
    bool RequestEntitlements();                                        // 0x004A1780: a member (DADM::Update 0x004A9060
                                                                       // passes the manager in ecx)
    bool RequestPurchase(ECBase::ECDynArray<int> ids);                 // 0x004A14B0
    bool RequestWalletBalance();                                       // 0x004A1380
    void ResolveAddInImage(unsigned int index);                        // 0x0049A7C0
    void SendAddInTelemetry();                                         // 0x00499880
    void SetOfferSeen(int offerId, bool seen);                         // 0x0049A730
    int SetAddInModuleSources(ECBase::ECString *moduleName,
                              unsigned char unload);       // 0x00499A30
    void SnapshotAddInItems();                             // 0x004A3CC0
    void Update();                                         // 0x0049B310
    ~OfferManager();                                       // 0x004A2AE0
    bool ReleaseOfferSource(const ECBase::ECString &name); // 0x00497A30
    void GetDecodedOfferText(const Offer *offer,
                             ECBase::ECString &outText);                // 0x0049A640
    void ParseEntitlementListResponse(const ECBase::ECString *xmlText); // 0x0049E6D0
    void ReleaseAllOfferSources();                                      // 0x004A2BA0
    bool LoadOffers();                                                  // 0x004A3D40
    bool RegisterAddInSources();                                        // 0x0049AA90

    ECBase::ECDynArray<AddInItem> addIns0; // +0x0
    ECBase::ECDynArray<AddInItem> addIns;  // +0x10: the destructor clears it with ECDynArray::Clear
    ECBase::ECDynArray<AddInItem> addIns2; // +0x20
    ECBase::ECDynArray<AddInItem *> u30;   // +0x30
    ECBase::ECDynArray<AddInItem *> u40;   // +0x40
    ECBase::ECDynArray<AddInItem *> u50;   // +0x50
    ECBase::ECDynArray<AddInItem *> u60;   // +0x60
    ECBase::ECDynArray<Offer> offers;      // +0x70
    ECBase::ECDynArray<Offer> offers80;    // +0x80
    unsigned char addInTelemetryPending;   // +0x90
    unsigned char offerAlertPending;       // +0x91
    char pad_0092[2];
    int unk94;                     // +0x94 entitlement response status
    unsigned char sourcesReleased; // +0x98
    unsigned char offersLoaded;    // +0x99
    unsigned char unk9A;           // +0x9A
};
typedef char OfferManager_off_addIns0[offsetof(OfferManager, addIns0) == 0x0 ? 1 : -1];
typedef char OfferManager_off_addIns[offsetof(OfferManager, addIns) == 0x10 ? 1 : -1];
typedef char OfferManager_off_addIns2[offsetof(OfferManager, addIns2) == 0x20 ? 1 : -1];
typedef char OfferManager_off_u30[offsetof(OfferManager, u30) == 0x30 ? 1 : -1];
typedef char OfferManager_off_u40[offsetof(OfferManager, u40) == 0x40 ? 1 : -1];
typedef char OfferManager_off_u50[offsetof(OfferManager, u50) == 0x50 ? 1 : -1];
typedef char OfferManager_off_u60[offsetof(OfferManager, u60) == 0x60 ? 1 : -1];
typedef char OfferManager_off_offers[offsetof(OfferManager, offers) == 0x70 ? 1 : -1];
typedef char OfferManager_off_offers80[offsetof(OfferManager, offers80) == 0x80 ? 1 : -1];
typedef char OfferManager_off_addInTelemetryPending[offsetof(OfferManager, addInTelemetryPending) == 0x90 ? 1 : -1];
typedef char OfferManager_off_offerAlertPending[offsetof(OfferManager, offerAlertPending) == 0x91 ? 1 : -1];
typedef char OfferManager_off_unk94[offsetof(OfferManager, unk94) == 0x94 ? 1 : -1];
typedef char OfferManager_off_sourcesReleased[offsetof(OfferManager, sourcesReleased) == 0x98 ? 1 : -1];
typedef char OfferManager_off_offersLoaded[offsetof(OfferManager, offersLoaded) == 0x99 ? 1 : -1];
typedef char OfferManager_off_unk9A[offsetof(OfferManager, unk9A) == 0x9A ? 1 : -1];
