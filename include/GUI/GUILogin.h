#pragma once
#include "NoWinClassMacros.h"
// GUI::GUILogin. Drafted by tools/gen_headers.py from the matched files;
// offsets checked below.
#include "SmartData/Attribute.h"
#include "GUI/GUIScene.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "ECBase/ECDynArray.h"
#include <string>
#include <stddef.h>
class GUIISOEntry;
namespace Messages {
class ClassInfo;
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

namespace GUI {
class GUILogin : public GUI::GUIScene {
public:
  DAO_DECLARE_CLASS_INFO_MEMBER(
      static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
  virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x0061C980
  virtual SmartData::SmartObject *Clone();     // override slot 1, 0x0061CE40
  virtual int RegisterClass();                 // override slot 2, 0x0061E900
  virtual void RegisterMessageHandlers();      // override slot 3, 0x0061E850
  virtual ~GUILogin();                         // override slot 4, 0x0061E570
  virtual void OnShow();                       // override slot 5, 0x0061B2B0
  virtual void Close();                        // override slot 6, 0x0061AC20
  void AddCountryEntry(const char *code, const char *name,
                       bool select); // 0x0061C520
  void AddLanguageEntry(
      const ECBase::ECString &isoCode,
      unsigned int stringRef); // 0x0061C680 (FillLanguageList 0x0061D750 passes
                               // a temporary ECString per code)
  void ClearCountryList();     // 0x0061C4C0
  void ClearLanguageList();    // 0x0061C4F0
  void FillLanguageList();     // 0x0061D750
  GUILogin();                  // 0x0061E950
  GUILogin(const GUILogin &other);   // 0x0061CBE0
  bool HandleLoginState(int status); // 0x0061CEB0
  bool HandleMessage_AcceptTOSMessage(
      void *message); // body uses the raw parameter  // 0x0061B170
  bool HandleMessage_BeginAccountCreationFlowMessage(
      void *message); // body uses the raw parameter  // 0x006193B0
  bool HandleMessage_CancelAccountCreationMessage(
      void *message); // body uses the raw parameter  // 0x0061D540
  bool HandleMessage_CancelTOSMessage(
      void *message); // body uses the raw parameter  // 0x0061D6B0
  bool HandleMessage_DoCancelLoginMessage(
      void *message); // body uses the raw parameter  // 0x0061B050
  bool HandleMessage_DoCreateAccountMessage(
      void *message); // body uses the raw parameter  // 0x0061BF10
  bool HandleMessage_DoLoginMessage(
      void *message); // body uses the raw parameter  // 0x0061AD40
  bool HandleMessage_DoLogoutMessage(
      void *message); // body uses the raw parameter  // 0x0061AE50
  bool HandleMessage_ErrorResultMessage(
      const ::ErrorResultMessage &message); // 0x0061B0E0
  bool HandleMessage_HandleOptionChangesMessage(
      void *message); // body uses the raw parameter  // 0x0061AFD0
  bool HandleMessage_SetForwardingIdMessage(
      void *message); // body uses the raw parameter  // 0x00619410
  bool HandleMessage_UpdateCountrySelectionMessage(
      void *message); // body uses the raw parameter  // 0x0061B4E0
  bool HandleMessage_UpdateLanguageSelectionMessage(
      void *message); // body uses the raw parameter  // 0x006193D0
  bool HandleMessage_ViewTOSMessage(
      void *message); // body uses the raw parameter  // 0x0061D650
  void RegisterHandler_AcceptTOSMessage();                // 0x0061BBB0
  void RegisterHandler_BeginAccountCreationFlowMessage(); // 0x0061BA30
  void RegisterHandler_CancelAccountCreationMessage();    // 0x0061E3F0
  void RegisterHandler_CancelTOSMessage();                // 0x0061E4F0
  void RegisterHandler_DoCancelLoginMessage();            // 0x0061B930
  void RegisterHandler_DoCreateAccountMessage();          // 0x0061C090
  void RegisterHandler_DoLoginMessage();                  // 0x0061B830
  void RegisterHandler_DoLogoutMessage();                 // 0x0061B8B0
  void RegisterHandler_ErrorResultMessage();              // 0x0061B9B0
  void RegisterHandler_HandleOptionChangesMessage();      // 0x0061BC30
  void RegisterHandler_SetForwardingIdMessage();          // 0x0061BCB0
  void RegisterHandler_UpdateCountrySelectionMessage();   // 0x0061BAB0
  void RegisterHandler_UpdateLanguageSelectionMessage();  // 0x0061BB30
  void RegisterHandler_ViewTOSMessage();                  // 0x0061E470
  void ResetAccountCreationChoices();                     // 0x006194E0
  void ResetTOSText();                                    // 0x00619430
  void SelectDefaultCountry();                            // 0x0061C2C0
  void SetEmail(
      ECBase::ECString
          email); // 0x00619340 (ret 0x1C: one by-value ECString; the email goes
                  // to s110's Set (Attribute<ECString> slot 21, const
                  // ECString&), then ~ECString 0x004C0DB0 on the by-value copy)
  void SetTOSText(void *text);                               // 0x0061B760
  void ShowErrorResult(int result, int a, const wchar_t *b); // 0x0061E590
  bool StoreAccountCreationDetails();                        // 0x0061B590

  // member types from the destructor 0x0061C760, which destroys each at its
  // offset: ~Attribute<ECString> 0x00403310, ~Attribute<int> 0x004039F0,
  // ~Attribute<bool> 0x004781D0,
  // ~Attribute<ECDynArray<GUIISOEntry*>,IndexedPointer> 0x0061C110
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      s0c0; // +0xC0
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      sE8; // +0xE8
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      s110; // +0x110
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      s138; // +0x138
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      s160; // +0x160
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      i188; // +0x188
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      i198; // +0x198
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      i1a8; // +0x1A8
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      s1b8; // +0x1B8
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      i1e0; // +0x1E0
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      i1f0; // +0x1F0
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      i200; // +0x200
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      b210; // +0x210
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      b220; // +0x220
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      s230; // +0x230: SetTOSText 0x0061B760 calls slot 21 (Set, [vftable+0x54])
            // on it with the decoded string; ResetTOSText 0x00619430 reads its
            // vftable
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      b258; // +0x258
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      b268; // +0x268
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      b278; // +0x278: SetTOSText 0x0061B760 calls slot 21 (Set) on it with 1
            // (push 1)
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      b288; // +0x288
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      i298; // +0x298
  SmartData::Attribute<
      ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup,
      SmartData::InternalStorage, SmartData::ObserverNotification>
      d2a8; // +0x2A8
  SmartData::Attribute<
      ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup,
      SmartData::InternalStorage, SmartData::ObserverNotification>
      d2c4; // +0x2C4
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      s2e0;              // +0x2E0
  bool flag308;          // +0x308
  bool flag309;          // +0x309
  unsigned char flag30a; // +0x30A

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
typedef char
    GUI__GUILogin_off_s0c0[offsetof(GUI::GUILogin, s0c0) == 0xC0 ? 1 : -1];
typedef char
    GUI__GUILogin_off_sE8[offsetof(GUI::GUILogin, sE8) == 0xE8 ? 1 : -1];
typedef char
    GUI__GUILogin_off_s110[offsetof(GUI::GUILogin, s110) == 0x110 ? 1 : -1];
typedef char
    GUI__GUILogin_off_s138[offsetof(GUI::GUILogin, s138) == 0x138 ? 1 : -1];
typedef char
    GUI__GUILogin_off_s160[offsetof(GUI::GUILogin, s160) == 0x160 ? 1 : -1];
typedef char
    GUI__GUILogin_off_i188[offsetof(GUI::GUILogin, i188) == 0x188 ? 1 : -1];
typedef char
    GUI__GUILogin_off_i198[offsetof(GUI::GUILogin, i198) == 0x198 ? 1 : -1];
typedef char
    GUI__GUILogin_off_i1a8[offsetof(GUI::GUILogin, i1a8) == 0x1A8 ? 1 : -1];
typedef char
    GUI__GUILogin_off_s1b8[offsetof(GUI::GUILogin, s1b8) == 0x1B8 ? 1 : -1];
typedef char
    GUI__GUILogin_off_i1e0[offsetof(GUI::GUILogin, i1e0) == 0x1E0 ? 1 : -1];
typedef char
    GUI__GUILogin_off_i1f0[offsetof(GUI::GUILogin, i1f0) == 0x1F0 ? 1 : -1];
typedef char
    GUI__GUILogin_off_i200[offsetof(GUI::GUILogin, i200) == 0x200 ? 1 : -1];
typedef char
    GUI__GUILogin_off_b210[offsetof(GUI::GUILogin, b210) == 0x210 ? 1 : -1];
typedef char
    GUI__GUILogin_off_b220[offsetof(GUI::GUILogin, b220) == 0x220 ? 1 : -1];
typedef char
    GUI__GUILogin_off_s230[offsetof(GUI::GUILogin, s230) == 0x230 ? 1 : -1];
typedef char
    GUI__GUILogin_off_b258[offsetof(GUI::GUILogin, b258) == 0x258 ? 1 : -1];
typedef char
    GUI__GUILogin_off_b268[offsetof(GUI::GUILogin, b268) == 0x268 ? 1 : -1];
typedef char
    GUI__GUILogin_off_b278[offsetof(GUI::GUILogin, b278) == 0x278 ? 1 : -1];
typedef char
    GUI__GUILogin_off_b288[offsetof(GUI::GUILogin, b288) == 0x288 ? 1 : -1];
typedef char
    GUI__GUILogin_off_i298[offsetof(GUI::GUILogin, i298) == 0x298 ? 1 : -1];
typedef char
    GUI__GUILogin_off_d2a8[offsetof(GUI::GUILogin, d2a8) == 0x2A8 ? 1 : -1];
typedef char
    GUI__GUILogin_off_d2c4[offsetof(GUI::GUILogin, d2c4) == 0x2C4 ? 1 : -1];
typedef char
    GUI__GUILogin_off_s2e0[offsetof(GUI::GUILogin, s2e0) == 0x2E0 ? 1 : -1];
typedef char GUI__GUILogin_off_flag308[offsetof(GUI::GUILogin, flag308) == 0x308
                                           ? 1
                                           : -1];
typedef char GUI__GUILogin_off_flag309[offsetof(GUI::GUILogin, flag309) == 0x309
                                           ? 1
                                           : -1];
typedef char GUI__GUILogin_off_flag30a[offsetof(GUI::GUILogin, flag30a) == 0x30A
                                           ? 1
                                           : -1];
typedef char GUILogin_size_check[sizeof(GUI::GUILogin) == 0x30C ? 1 : -1];
