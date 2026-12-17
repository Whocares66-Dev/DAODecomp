#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "AddInItem.h"
#include <string>
#include <vector>
#include <stddef.h>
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
                                 ECBase::ECString *out);          // 0x0049B7B0
    ECBase::ECDynArray<Offer> *GetOfferList();                    // 0x00497B60
    ECBase::ECDynArray<AddInItem> *GetAddInItems();               // 0x004621C0 (Stub::GetDword_0x0 / &addIns0)
    ECBase::ECDynArray<AddInItem *> *GetPresentationFlag1Items(); // 0x0050FC90 (Stub::GetAddress_0x30 /
                                                                  // &presentationFlag1Items)
    static ECBase::ECString GetOfferXmlText(const TiXmlElement *xmlElement); // 0x0049B420
    void HandlePurchaseResponse(ECBase::ECString *response);                 // 0x004A18D0
    void HandleWalletResponse(ECBase::ECString *responseText);               // 0x0049B5B0
    OfferManager();                                                          // 0x004A48C0
    void ProcessResponses(ECBase::ECDynArray<OnlineRec24> *responses);       // 0x004A1EB0
    void ReloadOffers();                                                     // 0x004A48A0
    bool RequestEntitlements();                        // 0x004A1780: a member (DADM::Update 0x004A9060
                                                       // passes the manager in ecx)
    bool RequestPurchase(ECBase::ECDynArray<int> ids); // 0x004A14B0
    bool RequestWalletBalance();                       // 0x004A1380
    void ResolveAddInImage(unsigned int index);        // 0x0049A7C0
    void SendAddInTelemetry();                         // 0x00499880
    void SetOfferSeen(int offerId, bool seen);         // 0x0049A730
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
    // +0x30..+0x60: BuildPresentationLists 0x0049E4C0 appends each add-in of addIns0 whose
    // presentationFlags (AddInItem::HasFlag 0x00497560) has bit 1, 2, 4 or 8 set
    ECBase::ECDynArray<AddInItem *> presentationFlag1Items; // +0x30
    ECBase::ECDynArray<AddInItem *> presentationFlag2Items; // +0x40
    ECBase::ECDynArray<AddInItem *> presentationFlag4Items; // +0x50
    ECBase::ECDynArray<AddInItem *> presentationFlag8Items; // +0x60
    ECBase::ECDynArray<Offer> offers;                       // +0x70
    ECBase::ECDynArray<Offer> offers80;                     // +0x80
    unsigned char addInTelemetryPending;                    // +0x90
    unsigned char offerAlertPending;                        // +0x91
    int entitlementStatus;                                  // +0x94: 404, the response title, or 200 for a content list
    unsigned char sourcesReleased;                          // +0x98
    unsigned char offersLoaded;                             // +0x99
    unsigned char unk9A;                                    // +0x9A
};
