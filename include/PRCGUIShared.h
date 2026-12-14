#pragma once

#include "SmartData/SmartObject.h"

class BuyDownloadMessage;
class DisplayInformationDialogMessage;
class InstallContentMessage;
class OpenTechnicalHelpMessage;
class RefreshBalanceAndEntitlementsMessage;
class RetryDownloadOrInstallMessage;
class SetAddInSeenMessage;
class SetOfferSeenMessage;
class UpdateGameMessage;

class PRCGUIShared : public SmartData::SmartObject
{
  public:
    static Messages::ClassInfo s_classInfo;
    static Messages::ClassInfo *StaticClassInfo(); // 0x004B2890

    PRCGUIShared(); // 0x004B4E50

    virtual Messages::ClassInfo *GetClassInfo(); // 0x004B2910
    virtual SmartData::SmartObject *Clone();     // 0x004B3BF0
    virtual void RegisterClass();                // 0x004B4E30
    virtual void RegisterMessageHandlers();      // 0x004B4DC0
    virtual ~PRCGUIShared();                     // 0x004B28F0

    bool HandleMessage(const ::BuyDownloadMessage &message);
    bool HandleMessage(const ::DisplayInformationDialogMessage &message);
    bool HandleMessage(const ::InstallContentMessage &message);
    bool HandleMessage(const ::OpenTechnicalHelpMessage &message);
    bool HandleMessage(const ::RefreshBalanceAndEntitlementsMessage &message);
    bool HandleMessage(const ::RetryDownloadOrInstallMessage &message);
    bool HandleMessage(const ::SetAddInSeenMessage &message);
    bool HandleMessage(const ::SetOfferSeenMessage &message);
    bool HandleMessage(const ::UpdateGameMessage &message);

    // Every caller passes the PRCGUIShared in ecx (DADM, OfferManager, CClientExoApp, DisplayInformationDialog);
    // the body does not use it.
    void ShowDialogBoxOk(unsigned int stringId); // 0x004B2C00
    bool ShowInstallContentPopup();              // 0x004B2CE0

    unsigned char installPopupShown; // +0x58: ShowInstallContentPopup sets it, a declined install clears it
};
