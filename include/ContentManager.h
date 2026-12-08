#pragma once
#include "NoWinClassMacros.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include "Messages/ClassInfo.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "ECBase/ECDynArray.h"
#include <vector>
#include <stddef.h>
#include "PRCDownloadingContent.h"
#include "PRCInstalledContent.h"
#include "PRCOffer.h"
class PRCOffer;
class PRCInstalledContent;
class PRCDownloadingContent;
namespace ECBase
{
class ECString;
}
namespace Messages
{
class ClassInfo;
}

typedef SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>, SmartData::IndexedPointerMemberLookup,
                             SmartData::InternalStorage, SmartData::ObserverNotification>
    AttrOffer;
typedef SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>, SmartData::IndexedPointerMemberLookup,
                             SmartData::InternalStorage, SmartData::ObserverNotification>
    AttrDownloading;
typedef SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup,
                             SmartData::InternalStorage, SmartData::ObserverNotification>
    AttrInstalled;

class ContentManager : public SmartData::SmartObject
{
  public:
    DAO_DECLARE_CLASS_INFO_OUT_OF_LINE()         // StaticClassInfo 0x004AF4B0
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x004AF510
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x004B1010
    virtual void RegisterClass();                // override slot 2, 0x004AF550
    virtual ~ContentManager();                   // override slot 4, 0x004B1080
    // virtual ~ContentManager();  // override slot 2 of the table at +8,
    // 0x004AF540 (not declared: secondary table) virtual ~ContentManager();  //
    // override slot 1 of the table at +28, 0x004AF520 (not declared: secondary
    // table) virtual ~ContentManager();  // override slot 0 of the table at +32,
    // 0x004AF530 (not declared: secondary table)
    void AddDownloadingContentForOffer(const ECBase::ECString &offerId); // 0x004B0A40
    void AddDownloadingContentForSelectedOffer();                        // 0x004B0D80
    void ClearDirtyFlags();                                              // 0x004AC4F0
    bool ClearPurchaseList();                                            // 0x004B07B0
    bool ConfirmPurchase();                                              // 0x004B0690
    ContentManager();                                                    // 0x004AE9B0
    ContentManager(const ContentManager &other);                         // 0x004AF720
    bool CopyAddInItemToDownloadingContent(const ECBase::ECString &contentId,
                                           PRCDownloadingContent *content); // 0x004AAD80
    int FindDownloadingContent(ECBase::ECString *contentId);                // 0x004AACF0
    int IncrementDownloadFailCount(ECBase::ECString *contentId);                        // 0x004AB290
    int IncrementInstallFailCount(ECBase::ECString *contentId);                         // 0x004AB360
    void MarkOffersDirty();                                                 // 0x004AA940
    void MarkProgressDirty();                                               // 0x004AA960
    void MarkStatusDirty();                                                 // 0x004AA980
    void Refresh(char refresh_wallet, char refresh_content);                // 0x004B0660
    void RefreshPurchaseOffer();                                            // 0x004AAAB0
    PRCInstalledContent *ContentIdAt(unsigned index);                       // 0x004AAA40
    bool OpenRedeemCodePage();                                              // 0x004A9570
    void RefreshPurchaseState();                                            // 0x004AB470
    void RemoveDownloadingContent(ECBase::ECString *contentId);                         // 0x004AB7C0
    void SelectPurchaseOffer(ECBase::ECString *offerId);                                // 0x004AB430
    void SetWalletBalance(int value);                                       // 0x004A9550
    void ShowPendingPopup();                                                // 0x004AA820
    int UpdateDownloadProgress(ECBase::ECString *contentId, int status, int percent, int requestId, bool update,
                               bool refresh); // 0x004B07C0
    void UpdateInstalledContentList();        // 0x004B0120
    bool FillDownloadingContentFromOffer(ECBase::ECString *contentId,
                                         PRCDownloadingContent *content); // 0x004AAFD0
    void UpdateOfferList();                              // 0x004AFAE0
    int ValidatePurchase();                              // 0x004B10A0

    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        dirtyOfferCount; // +0x58
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        dirtyProgressCount; // +0x68
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        dirtyStatusCount;             // +0x78
    AttrInstalled installedContentList;   // +0x88
    AttrDownloading downloadingContentList; // +0xA4
    AttrOffer offersList;       // +0xC0
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        purchaseOfferId; // +0xDC
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        purchaseOfferTitle; // +0x104
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        purchaseOfferImage; // +0x12C
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        purchaseOfferDescription; // +0x154
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        purchaseAlreadyOwn; // +0x17C
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        walletBalance; // +0x18C
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        purchasePrice; // +0x19C
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        entitlementQueryActive; // +0x1AC
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        journalOfferListVisible; // +0x1BC
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        journalProgressListVisible; // +0x1CC
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        journalEnabledListVisible;                     // +0x1DC
    char field_0x1EC;                    // +0x1EC
    char pad_01ED[0x3];                  // +0x1ED nothing proves a field here
    ECBase::ECDynArray<int> field_0x1F0; // +0x1F0
};
typedef char ContentManager_off_dirtyOfferCount[offsetof(ContentManager, dirtyOfferCount) == 0x58 ? 1 : -1];
typedef char ContentManager_off_dirtyProgressCount[offsetof(ContentManager, dirtyProgressCount) == 0x68 ? 1 : -1];
typedef char ContentManager_off_dirtyStatusCount[offsetof(ContentManager, dirtyStatusCount) == 0x78 ? 1 : -1];
typedef char ContentManager_off_installedContentList[offsetof(ContentManager, installedContentList) == 0x88 ? 1 : -1];
typedef char ContentManager_off_downloadingContentList[offsetof(ContentManager, downloadingContentList) == 0xA4 ? 1 : -1];
typedef char ContentManager_off_offersList[offsetof(ContentManager, offersList) == 0xC0 ? 1 : -1];
typedef char ContentManager_off_purchaseOfferId[offsetof(ContentManager, purchaseOfferId) == 0xDC ? 1 : -1];
typedef char ContentManager_off_purchaseOfferTitle[offsetof(ContentManager, purchaseOfferTitle) == 0x104 ? 1 : -1];
typedef char ContentManager_off_purchaseOfferImage[offsetof(ContentManager, purchaseOfferImage) == 0x12C ? 1 : -1];
typedef char ContentManager_off_purchaseOfferDescription[offsetof(ContentManager, purchaseOfferDescription) == 0x154 ? 1 : -1];
typedef char ContentManager_off_purchaseAlreadyOwn[offsetof(ContentManager, purchaseAlreadyOwn) == 0x17C ? 1 : -1];
typedef char ContentManager_off_walletBalance[offsetof(ContentManager, walletBalance) == 0x18C ? 1 : -1];
typedef char ContentManager_off_purchasePrice[offsetof(ContentManager, purchasePrice) == 0x19C ? 1 : -1];
typedef char ContentManager_off_entitlementQueryActive[offsetof(ContentManager, entitlementQueryActive) == 0x1AC ? 1 : -1];
typedef char ContentManager_off_journalOfferListVisible[offsetof(ContentManager, journalOfferListVisible) == 0x1BC ? 1 : -1];
typedef char ContentManager_off_journalProgressListVisible[offsetof(ContentManager, journalProgressListVisible) == 0x1CC ? 1 : -1];
typedef char ContentManager_off_journalEnabledListVisible[offsetof(ContentManager, journalEnabledListVisible) == 0x1DC ? 1 : -1];
typedef char ContentManager_off_field_0x1EC[offsetof(ContentManager, field_0x1EC) == 0x1EC ? 1 : -1];
typedef char ContentManager_off_field_0x1F0[offsetof(ContentManager, field_0x1F0) == 0x1F0 ? 1 : -1];
