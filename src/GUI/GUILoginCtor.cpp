#include "GUI/GUILogin.h"
#include "SmartData/TokenManager.h"
#include "Messages/MessageFactoryRegistry.h"

#include "DoLoginMessage.h"
#include "DoLogoutMessage.h"
#include "DoCancelLoginMessage.h"
#include "ErrorResultMessage.h"
#include "BeginAccountCreationFlowMessage.h"
#include "UpdateCountrySelectionMessage.h"
#include "UpdateLanguageSelectionMessage.h"
#include "DoCreateAccountMessage.h"
#include "CancelAccountCreationMessage.h"
#include "ViewTOSMessage.h"
#include "CancelTOSMessage.h"
#include "AcceptTOSMessage.h"
#include "HandleOptionChangesMessage.h"
#include "SetForwardingIdMessage.h"

// VC8 can see the integer attribute constructor here and still calls it out of line.
template <>
inline __declspec(noinline) SmartData::Attribute<int>::Attribute(const int &initialValue) throw()
    : InternalStorage<int>(initialValue)
{
}

// FUNCTION: 0x0061E950
GUI::GUILogin::GUILogin()
    : GUIScene(L"Login", L"login", 6, 0, 0x20), d2a8(ECBase::ECDynArray<GUIISOEntry *>(0)),
      d2c4(ECBase::ECDynArray<GUIISOEntry *>(0))
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUILogin", this);

    AddNamedMember(L"LoginTitle", &s0c0);
    AddNamedMember(L"LoginDescription", &sE8);
    AddNamedMember(L"Email", &s110);
    AddNamedMember(L"Password", &s138);
    AddNamedMember(L"Password2", &s160);
    AddNamedMember(L"DOBDay", &i188);
    AddNamedMember(L"DOBMonth", &i198);
    AddNamedMember(L"DOBYear", &i1a8);
    AddNamedMember(L"Language", &s1b8);
    AddNamedMember(L"CountryIndex", &i1e0);
    AddNamedMember(L"LanguageIndex", &i1f0);
    AddNamedMember(L"LocaleLanguageIndex", &i200);
    AddNamedMember(L"BWContact", &b210);
    AddNamedMember(L"Contact", &b220);
    AddNamedMember(L"TOSText", &s230);
    AddNamedMember(L"TOSAgree", &b258);
    AddNamedMember(L"TOSRead", &b268);
    AddNamedMember(L"TOSLoaded", &b278);
    AddNamedMember(L"CustomLanguageSelected", &b288);
    AddNamedMember(L"LoginReason", &i298);
    AddNamedMember(L"CountryList", &d2a8);
    AddNamedMember(L"LanguageList", &d2c4);
    AddNamedMember(L"ForwardingPurchaseId", &s2e0);

    MessageFactoryRegistry::Get()->RegisterText<DoLoginMessage>(L"DoLoginMessage");
    MessageFactoryRegistry::Get()->RegisterText<DoLogoutMessage>(L"DoLogoutMessage");
    MessageFactoryRegistry::Get()->RegisterText<DoCancelLoginMessage>(L"DoCancelLoginMessage");
    MessageFactoryRegistry::Get()->RegisterText<ErrorResultMessage>(L"ErrorResultMessage");
    MessageFactoryRegistry::Get()->RegisterText<BeginAccountCreationFlowMessage>(L"BeginAccountCreationFlowMessage");
    MessageFactoryRegistry::Get()->RegisterText<UpdateCountrySelectionMessage>(L"UpdateCountrySelectionMessage");
    MessageFactoryRegistry::Get()->RegisterText<UpdateLanguageSelectionMessage>(L"UpdateLanguageSelectionMessage");
    MessageFactoryRegistry::Get()->RegisterText<DoCreateAccountMessage>(L"DoCreateAccountMessage");
    MessageFactoryRegistry::Get()->RegisterText<CancelAccountCreationMessage>(L"CancelAccountCreationMessage");
    MessageFactoryRegistry::Get()->RegisterText<ViewTOSMessage>(L"ViewTOSMessage");
    MessageFactoryRegistry::Get()->RegisterText<CancelTOSMessage>(L"CancelTOSMessage");
    MessageFactoryRegistry::Get()->RegisterText<AcceptTOSMessage>(L"AcceptTOSMessage");
    MessageFactoryRegistry::Get()->RegisterText<HandleOptionChangesMessage>(L"HandleOptionChangesMessage");
    MessageFactoryRegistry::Get()->RegisterText<SetForwardingIdMessage>(L"SetForwardingIdMessage");

    s2e0.Set(L"");
    flag308 = false;
    flag309 = false;
    flag30a = 0;
    sE8.Set(L"");
    i1e0.Set(0);
    i1f0.Set(0);
    i200.Set(0);
    b278.Set(false);
    b288.Set(false);
    b210.Set(true);
}
