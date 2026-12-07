#pragma once

#include "SmartData/SmartObject.h"
#include <stddef.h>

class BuyDownloadMessage;
class DisplayInformationDialogMessage;
class InstallContentMessage;
class MessageRegistry;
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

    static void __fastcall RegisterHandler_RefreshBalanceAndEntitlementsMessage(
        MessageRegistry *registry);                                                                    // 0x004B3CB0
    static void __fastcall RegisterHandler_InstallContentMessage(MessageRegistry *registry);           // 0x004B3D10
    static void __fastcall RegisterHandler_DisplayInformationDialogMessage(MessageRegistry *registry); // 0x004B3D70
    static void __fastcall RegisterHandler_OpenTechnicalHelpMessage(MessageRegistry *registry);        // 0x004B3DD0
    static void __fastcall RegisterHandler_UpdateGameMessage(MessageRegistry *registry);               // 0x004B3E30
    static void __fastcall RegisterHandler_RetryDownloadOrInstallMessage(MessageRegistry *registry);   // 0x004B3F90
    static void __fastcall RegisterHandler_SetOfferSeenMessage(MessageRegistry *registry);             // 0x004B43C0
    static void __fastcall RegisterHandler_SetAddInSeenMessage(MessageRegistry *registry);             // 0x004B4420
    static void __fastcall RegisterHandler_BuyDownloadMessage(MessageRegistry *registry);              // 0x004B46A0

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

    unsigned char flag58;
};

typedef char PRCGUIShared_flag58_offset[offsetof(PRCGUIShared, flag58) == 0x58 ? 1 : -1];
typedef char PRCGUIShared_size[sizeof(PRCGUIShared) == 0x5C ? 1 : -1];
