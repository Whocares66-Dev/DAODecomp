#pragma once
#include "NoWinClassMacros.h"
#include "SmartData/Attribute.h"
#include "GUI/GUIScene.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "ECBase/ECDynArray.h"
#include "GUIISOEntry.h"
#include "IGUISystem.h"
#include "Game/ScriptConstants.h"

namespace Fesl
{
struct FieldError;
}
class AcceptTOSMessage;
class BeginAccountCreationFlowMessage;
class CancelAccountCreationMessage;
class CancelTOSMessage;
class DoCancelLoginMessage;
class DoCreateAccountMessage;
class DoLoginMessage;
class DoLogoutMessage;
class ErrorResultMessage;
class HandleOptionChangesMessage;
class SetForwardingIdMessage;
class UpdateCountrySelectionMessage;
class UpdateLanguageSelectionMessage;
class ViewTOSMessage;

namespace GUI
{
// Clone allocates 0x30C bytes at 0x0061CE64.
class GUILogin : public GUI::GUIScene
{
  public:
    static GUILogin *FromSystem(IGUISystem &gui)
    {
        return static_cast<GUILogin *>(gui.Scene(ScriptConst::GUI_LOGIN));
    }

    enum LoginState
    {
        LoginStateSuccess = 1,
        LoginStateConnectionUnavailable = 7,
    };

    enum
    {
        LoginViewTOS = 0x35
    };

    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x0061C980
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x0061CE40
    virtual void RegisterClass();                // override slot 2, 0x0061E900
    virtual void RegisterMessageHandlers();      // override slot 3, 0x0061E850
    virtual ~GUILogin();                         // 0x0061C760, slot 4 points to the deleting destructor at 0x0061E570
    virtual void OnShow();                       // override slot 5, 0x0061B2B0
    virtual void Close();                        // override slot 6, 0x0061AC20
    void AddCountryEntry(const char *code, const char *name,
                         bool select); // 0x0061C520
    void AddLanguageEntry(const ECBase::ECString &isoCode,
                          unsigned int stringRef); // 0x0061C680 (FillLanguageList 0x0061D750 passes
                                                   // a temporary ECString per code)
    void ClearCountryList();                       // 0x0061C4C0
    void ClearLanguageList();                      // 0x0061C4F0
    void FillLanguageList();                       // 0x0061D750
    GUILogin();                                    // 0x0061E950
    GUILogin(const GUILogin &other);               // 0x0061CBE0
    bool HandleLoginState(int status);             // 0x0061CEB0
    void ResetAccountCreationChoices();            // 0x006194E0
    void ResetTOSText();                           // 0x00619430
    void SelectDefaultCountry();                   // 0x0061C2C0
    void SetEmail(ECBase::ECString email);         // 0x00619340 (ret 0x1C: one by-value ECString; the email goes
                                                   // to email's Set (Attribute<ECString> slot 21, const
                                                   // ECString&), then ~ECString 0x004C0DB0 on the by-value copy)
    void SetTOSText(char *text);                   // 0x0061B760
    void ShowErrorResult(int result, int count, const Fesl::FieldError *errors); // 0x0061E590
    bool StoreAccountCreationDetails();                                          // 0x0061B590

    // member types from the destructor 0x0061C760, which destroys each at its
    // offset: ~Attribute<ECString> 0x00403310, ~Attribute<int> 0x004039F0,
    // ~Attribute<bool> 0x004781D0,
    // ~Attribute<ECDynArray<GUIISOEntry*>,IndexedPointer> 0x0061C110
    SmartData::Attribute<ECBase::ECString> loginTitle;       // +0xC0
    SmartData::Attribute<ECBase::ECString> loginDescription; // +0xE8
    SmartData::Attribute<ECBase::ECString> email;            // +0x110
    SmartData::Attribute<ECBase::ECString> password;         // +0x138
    SmartData::Attribute<ECBase::ECString> password2;        // +0x160
    SmartData::Attribute<int> dobDay;                        // +0x188
    SmartData::Attribute<int> dobMonth;                      // +0x198
    SmartData::Attribute<int> dobYear;                       // +0x1A8
    SmartData::Attribute<ECBase::ECString> language;         // +0x1B8
    SmartData::Attribute<int> countryIndex;                  // +0x1E0
    SmartData::Attribute<int> languageIndex;                 // +0x1F0
    SmartData::Attribute<int> localeLanguageIndex;           // +0x200
    SmartData::Attribute<bool> bwContact;                    // +0x210
    SmartData::Attribute<bool> contact;                      // +0x220
    SmartData::Attribute<ECBase::ECString> tosText; // +0x230: SetTOSText 0x0061B760 calls slot 21 (Set, [vftable+0x54])
                                                    // on it with the decoded string; ResetTOSText 0x00619430 reads its
                                                    // vftable
    SmartData::Attribute<bool> tosAgree;            // +0x258
    SmartData::Attribute<bool> tosRead;             // +0x268
    SmartData::Attribute<bool> tosLoaded;           // +0x278: SetTOSText 0x0061B760 calls slot 21 (Set) on it with 1
                                                    // (push 1)
    SmartData::Attribute<bool> customLanguageSelected; // +0x288
    SmartData::Attribute<int> loginReason;             // +0x298
    SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>
        countryList; // +0x2A8
    SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>
        languageList;                                            // +0x2C4
    SmartData::Attribute<ECBase::ECString> forwardingPurchaseId; // +0x2E0
    bool accountCreationFlow; // +0x308, inferred from OnCountryListReceived and the new-account scene
    bool tosAcceptanceSent;   // +0x309, guards AcceptTermsOfService in DoCreateAccount
    unsigned char flag30a;    // +0x30A

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::AcceptTOSMessage &message);
    bool HandleMessage(const ::BeginAccountCreationFlowMessage &message);
    bool HandleMessage(const ::CancelAccountCreationMessage &message);
    bool HandleMessage(const ::CancelTOSMessage &message);
    bool HandleMessage(const ::DoCancelLoginMessage &message);
    bool HandleMessage(const ::DoCreateAccountMessage &message);
    bool HandleMessage(const ::DoLoginMessage &message);
    bool HandleMessage(const ::DoLogoutMessage &message);
    bool HandleMessage(const ::ErrorResultMessage &message);
    bool HandleMessage(const ::HandleOptionChangesMessage &message);
    bool HandleMessage(const ::SetForwardingIdMessage &message);
    bool HandleMessage(const ::UpdateCountrySelectionMessage &message);
    bool HandleMessage(const ::UpdateLanguageSelectionMessage &message);
    bool HandleMessage(const ::ViewTOSMessage &message);
};
} // namespace GUI
