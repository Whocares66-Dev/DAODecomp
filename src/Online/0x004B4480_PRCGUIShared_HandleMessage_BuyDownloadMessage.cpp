// The SDK and intrinsics headers disagree on these two declarations.
#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "ECBase/ECString.h"
#include <vector>

// The message header owns its compact legacy string layout.
#define wstring MessageWideString
#include "BuyDownloadMessage.h"
#undef wstring
// Candidate for 0x004B4480 PRCGUIShared::HandleMessage_BuyDownloadMessage.

namespace std
{
template <> class vector<unsigned int, allocator<unsigned int> >
{
  public:
    int pad[4];
    void push_back(const unsigned int &value);
};
} // namespace std

// Preserve the popup's visible buffer and its original /GS stack frame.
#define wstring PopupWideString
#include <PopupData.h>
#undef wstring

namespace GUI
{
class GUILogin;
}

class IGUISystem
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual GUI::GUILogin *vf60(unsigned int id);
};

namespace SmartData
{
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
template <class T, class L, class S, class N> class Attribute
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void vf54(const T &value);
};
} // namespace SmartData

namespace GUI
{
class GUILogin
{
  public:
    int pad0[0x2e0 / 4];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        unk2E0;
};
} // namespace GUI

class CClientExoApp
{
  public:
    int pad0[0x158 / 4];
    IGUISystem *guiSystem;
};
extern CClientExoApp *g_clientExoApp;

class OnlineFeatures
{
  public:
    char pad0[0x11c];
    std::vector<unsigned int> unk11C;
    char pad1[0x6d20 - 0x11c - sizeof(std::vector<unsigned int>)];
    class ContentManager *contentManager;
};

#include "EclipseGame.h"

class ContentManager
{
  public:
    void SelectPurchaseOffer(const ECBase::ECString &offerId);
    int ValidatePurchase();
};

namespace GUI
{
void __stdcall ShowDialogBoxOk(unsigned int param_1);
}

class PRCGUIShared
{
  public:
    bool HandleMessage_BuyDownloadMessage(volatile uintptr_t messageAddress);
};

// The caller supplies a receiver in ECX when it calls the stdcall dialog
// function. Adapt its call convention while keeping its address-library name.
typedef void(__thiscall *DialogCallback)(PRCGUIShared *, unsigned int);

__forceinline void ShowPurchaseDialog(PRCGUIShared *context, unsigned int stringId)
{
    reinterpret_cast<DialogCallback>(&GUI::ShowDialogBoxOk)(context, stringId);
}

// FUNCTION: 0x004B4480
bool PRCGUIShared::HandleMessage_BuyDownloadMessage(volatile uintptr_t messageAddress)
{
    // VC8 saves the receiver before loading the message from its incoming stack
    // slot.
    _ReadBarrier();
    const BuyDownloadMessage &message = *reinterpret_cast<const BuyDownloadMessage *>(messageAddress);
    bool result = false;
    if (EclipseGame::Get() != 0)
    {
        ContentManager *contentManager = EclipseGame::Get()->GetOnlineFeatures()->contentManager;
        if (contentManager)
        {
            contentManager->SelectPurchaseOffer(reinterpret_cast<const ECBase::ECString &>(message.name));
            int status = contentManager->ValidatePurchase();
            unsigned int id;
            PopupData popup;
            switch (status)
            {
            case 1:
                if (g_clientExoApp && g_clientExoApp->guiSystem)
                {
                    id = 0x27;
                    OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
                    features->unk11C.push_back(id);
                    GUI::GUILogin *target = g_clientExoApp->guiSystem->vf60(0x27);
                    if (target)
                    {
                        target->unk2E0.vf54(reinterpret_cast<const ECBase::ECString &>(message.name));
                    }
                }
                break;
            case 6:
                ShowPurchaseDialog(this, 0x5c04e);
                break;
            case 3:
                ShowPurchaseDialog(this, 0x60ac8);
                break;
            case 8:
                ShowPurchaseDialog(this, 0x636e6);
                break;
            case 9:
                ShowPurchaseDialog(this, 0x636e7);
                break;
            case 4:
            case 10:
                ShowPurchaseDialog(this, 0x5cfe4);
                break;
            case 11:
                ShowPurchaseDialog(this, 0x6033e);
                break;
            case 5:
                ShowPurchaseDialog(this, 0x5cfe3);
                break;
            case 0:
                if (g_clientExoApp && g_clientExoApp->guiSystem)
                {
                    id = 0x32;
                    OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
                    features->unk11C.push_back(id);
                    result = true;
                }
                break;
            }
        }
    }
    return result;
}
