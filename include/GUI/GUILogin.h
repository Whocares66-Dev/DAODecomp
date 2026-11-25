#pragma once
// GUI::GUILogin. Drafted by tools/gen_headers.py from the matched files; offsets checked below.
#include "SmartData/Attribute.h"
#include "GUI/GUIScene.h"
#include "Stub.h"
#include <string>
#include <stddef.h>
class ActiveWidget; class AttrBool; class AttrDyn; class AttrInt; class AttrString; class TextSink;
namespace Messages { class ClassInfo; }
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
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo* (*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo* GetClassInfo();  // override slot 0, 0x0061C980
    virtual void* Clone();  // override slot 1, 0x0061CE40
    virtual int RegisterClass();  // override slot 2, 0x0061E900
    virtual void RegisterMessageHandlers();  // override slot 3, 0x0061E850
    virtual ~GUILogin();  // override slot 4, 0x0061E570
    virtual void OnShow();  // override slot 5, 0x0061B2B0
    virtual void Close();  // override slot 6, 0x0061AC20
    void AddCountryEntry(const char* code, const char* name, bool select);  // 0x0061C520
    void AddLanguageEntry(unsigned int isoCode, unsigned int stringRef);  // 0x0061C680
    void ClearCountryList();  // 0x0061C4C0
    void ClearLanguageList();  // 0x0061C4F0
    void FillLanguageList();  // 0x0061D750
    GUILogin(const GUILogin& other);  // 0x0061CBE0
    bool HandleLoginState(int status);  // 0x0061CEB0
    bool HandleMessage_AcceptTOSMessage(void* message);   // body uses the raw parameter  // 0x0061B170
    bool HandleMessage_BeginAccountCreationFlowMessage(void* message);   // body uses the raw parameter  // 0x006193B0
    bool HandleMessage_CancelAccountCreationMessage(void* message);   // body uses the raw parameter  // 0x0061D540
    bool HandleMessage_CancelTOSMessage(void* message);   // body uses the raw parameter  // 0x0061D6B0
    bool HandleMessage_DoCancelLoginMessage(void* message);   // body uses the raw parameter  // 0x0061B050
    bool HandleMessage_DoCreateAccountMessage(void* message);   // body uses the raw parameter  // 0x0061BF10
    bool HandleMessage_DoLoginMessage(void* message);   // body uses the raw parameter  // 0x0061AD40
    bool HandleMessage_DoLogoutMessage(void* message);   // body uses the raw parameter  // 0x0061AE50
    bool HandleMessage_ErrorResultMessage(const ::ErrorResultMessage& message);  // 0x0061B0E0
    bool HandleMessage_HandleOptionChangesMessage(void* message);   // body uses the raw parameter  // 0x0061AFD0
    bool HandleMessage_SetForwardingIdMessage(void* message);   // body uses the raw parameter  // 0x00619410
    bool HandleMessage_UpdateCountrySelectionMessage(void* message);   // body uses the raw parameter  // 0x0061B4E0
    bool HandleMessage_UpdateLanguageSelectionMessage(void* message);   // body uses the raw parameter  // 0x006193D0
    bool HandleMessage_ViewTOSMessage(void* message);   // body uses the raw parameter  // 0x0061D650
    void RegisterHandler_AcceptTOSMessage();  // 0x0061BBB0
    void RegisterHandler_BeginAccountCreationFlowMessage();  // 0x0061BA30
    void RegisterHandler_CancelAccountCreationMessage();  // 0x0061E3F0
    void RegisterHandler_CancelTOSMessage();  // 0x0061E4F0
    void RegisterHandler_DoCancelLoginMessage();  // 0x0061B930
    void RegisterHandler_DoCreateAccountMessage();  // 0x0061C090
    void RegisterHandler_DoLoginMessage();  // 0x0061B830
    void RegisterHandler_DoLogoutMessage();  // 0x0061B8B0
    void RegisterHandler_ErrorResultMessage();  // 0x0061B9B0
    void RegisterHandler_HandleOptionChangesMessage();  // 0x0061BC30
    void RegisterHandler_SetForwardingIdMessage();  // 0x0061BCB0
    void RegisterHandler_UpdateCountrySelectionMessage();  // 0x0061BAB0
    void RegisterHandler_UpdateLanguageSelectionMessage();  // 0x0061BB30
    void RegisterHandler_ViewTOSMessage();  // 0x0061E470
    void ResetAccountCreationChoices();  // 0x006194E0
    void ResetTOSText();  // 0x00619430
    void SelectDefaultCountry();  // 0x0061C2C0
    void SetEmail(std::wstring email, int a, int b);  // 0x00619340
    void SetTOSText(void* text);  // 0x0061B760
    void ShowErrorResult(int result,int a,const wchar_t* b);  // 0x0061E590
    bool StoreAccountCreationDetails();  // 0x0061B590

    char s0c0[16];  // +0xC0, type AttrString has no real header yet: bytes
    int p0[6];  // +0xD0
    char sE8[16];  // +0xE8, type AttrString has no real header yet: bytes
    int p1[6];  // +0xF8
    char sink110[4];  // +0x110, type TextSink has no real header yet: bytes
    char pad_0114[0xC];  // +0x114 nothing proves a field here
    int p2[6];  // +0x120
    char sink138[4];  // +0x138, type TextSink has no real header yet: bytes
    char pad_013C[0xC];  // +0x13C nothing proves a field here
    int p3[6];  // +0x148
    char sink160[4];  // +0x160, type TextSink has no real header yet: bytes
    char pad_0164[0xC];  // +0x164 nothing proves a field here
    int p4[6];  // +0x170
    char i188[16];  // +0x188, type AttrInt has no real header yet: bytes
    char i198[16];  // +0x198, type AttrInt has no real header yet: bytes
    char i1a8[16];  // +0x1A8, type AttrInt has no real header yet: bytes
    char s1b8[16];  // +0x1B8, type AttrString has no real header yet: bytes
    int p5[6];  // +0x1C8
    char choice1e0[4];  // +0x1E0, type SmartData::Attribute not declarable here
    char pad_01E4[0xC];  // +0x1E4 nothing proves a field here
    char i1f0[16];  // +0x1F0, type AttrInt has no real header yet: bytes
    char i200[4];  // +0x200, type AttrInt has no real header yet: bytes
    char pad_0204[0xC];  // +0x204 nothing proves a field here
    char b210[16];  // +0x210, type AttrBool has no real header yet: bytes
    char b220[16];  // +0x220, type AttrBool has no real header yet: bytes
    char s230[16];  // +0x230, type AttrString has no real header yet: bytes
    int p6[6];  // +0x240
    char widget258[4];  // +0x258, type ActiveWidget has no real header yet: bytes
    char pad_025C[0xC];  // +0x25C nothing proves a field here
    char widget268[4];  // +0x268, type ActiveWidget has no real header yet: bytes
    char pad_026C[0xC];  // +0x26C nothing proves a field here
    char b278[16];  // +0x278, type AttrBool has no real header yet: bytes
    char b288[16];  // +0x288, type AttrBool has no real header yet: bytes
    char i298[16];  // +0x298, type AttrInt has no real header yet: bytes
    char d2a8[4];  // +0x2A8, type AttrDyn has no real header yet: bytes
    char pad_02AC[0xC];  // +0x2AC nothing proves a field here
    int p7[3];  // +0x2B8
    Stub d2c4;  // +0x2C4
    char pad_02C5[0xF];  // +0x2C5 nothing proves a field here
    int p8[3];  // +0x2D4
    char s2e0[16];  // +0x2E0, type AttrString has no real header yet: bytes
    int p9[6];  // +0x2F0
    bool flag308;  // +0x308
    bool flag309;  // +0x309
    unsigned char flag30a;  // +0x30A

    // Overloads the handler templates are named by (Messages/Private/MemberFunctionMessageHandler.h); the
    // registrations in the sources use the library-named HandleMessage_<Message> members.
public:
    bool HandleMessage(const ::AcceptTOSMessage& message);
    bool HandleMessage(const ::BeginAccountCreationFlowMessage& message);
    bool HandleMessage(const ::CancelAccountCreationMessage& message);
    bool HandleMessage(const ::CancelTOSMessage& message);
    bool HandleMessage(const ::DoCancelLoginMessage& message);
    bool HandleMessage(const ::DoCreateAccountMessage& message);
    bool HandleMessage(const ::DoLoginMessage& message);
    bool HandleMessage(const ::DoLogoutMessage& message);
    bool HandleMessage(const ::ErrorResultMessage& message);
    bool HandleMessage(const ::HandleOptionChangesMessage& message);
    bool HandleMessage(const ::SetForwardingIdMessage& message);
    bool HandleMessage(const ::UpdateCountrySelectionMessage& message);
    bool HandleMessage(const ::UpdateLanguageSelectionMessage& message);
    bool HandleMessage(const ::ViewTOSMessage& message);
};
}
typedef char GUI__GUILogin_off_s0c0[offsetof(GUI::GUILogin, s0c0) == 0xC0 ? 1 : -1];
typedef char GUI__GUILogin_off_p0[offsetof(GUI::GUILogin, p0) == 0xD0 ? 1 : -1];
typedef char GUI__GUILogin_off_sE8[offsetof(GUI::GUILogin, sE8) == 0xE8 ? 1 : -1];
typedef char GUI__GUILogin_off_p1[offsetof(GUI::GUILogin, p1) == 0xF8 ? 1 : -1];
typedef char GUI__GUILogin_off_sink110[offsetof(GUI::GUILogin, sink110) == 0x110 ? 1 : -1];
typedef char GUI__GUILogin_off_p2[offsetof(GUI::GUILogin, p2) == 0x120 ? 1 : -1];
typedef char GUI__GUILogin_off_sink138[offsetof(GUI::GUILogin, sink138) == 0x138 ? 1 : -1];
typedef char GUI__GUILogin_off_p3[offsetof(GUI::GUILogin, p3) == 0x148 ? 1 : -1];
typedef char GUI__GUILogin_off_sink160[offsetof(GUI::GUILogin, sink160) == 0x160 ? 1 : -1];
typedef char GUI__GUILogin_off_p4[offsetof(GUI::GUILogin, p4) == 0x170 ? 1 : -1];
typedef char GUI__GUILogin_off_i188[offsetof(GUI::GUILogin, i188) == 0x188 ? 1 : -1];
typedef char GUI__GUILogin_off_i198[offsetof(GUI::GUILogin, i198) == 0x198 ? 1 : -1];
typedef char GUI__GUILogin_off_i1a8[offsetof(GUI::GUILogin, i1a8) == 0x1A8 ? 1 : -1];
typedef char GUI__GUILogin_off_s1b8[offsetof(GUI::GUILogin, s1b8) == 0x1B8 ? 1 : -1];
typedef char GUI__GUILogin_off_p5[offsetof(GUI::GUILogin, p5) == 0x1C8 ? 1 : -1];
typedef char GUI__GUILogin_off_choice1e0[offsetof(GUI::GUILogin, choice1e0) == 0x1E0 ? 1 : -1];
typedef char GUI__GUILogin_off_i1f0[offsetof(GUI::GUILogin, i1f0) == 0x1F0 ? 1 : -1];
typedef char GUI__GUILogin_off_i200[offsetof(GUI::GUILogin, i200) == 0x200 ? 1 : -1];
typedef char GUI__GUILogin_off_b210[offsetof(GUI::GUILogin, b210) == 0x210 ? 1 : -1];
typedef char GUI__GUILogin_off_b220[offsetof(GUI::GUILogin, b220) == 0x220 ? 1 : -1];
typedef char GUI__GUILogin_off_s230[offsetof(GUI::GUILogin, s230) == 0x230 ? 1 : -1];
typedef char GUI__GUILogin_off_p6[offsetof(GUI::GUILogin, p6) == 0x240 ? 1 : -1];
typedef char GUI__GUILogin_off_widget258[offsetof(GUI::GUILogin, widget258) == 0x258 ? 1 : -1];
typedef char GUI__GUILogin_off_widget268[offsetof(GUI::GUILogin, widget268) == 0x268 ? 1 : -1];
typedef char GUI__GUILogin_off_b278[offsetof(GUI::GUILogin, b278) == 0x278 ? 1 : -1];
typedef char GUI__GUILogin_off_b288[offsetof(GUI::GUILogin, b288) == 0x288 ? 1 : -1];
typedef char GUI__GUILogin_off_i298[offsetof(GUI::GUILogin, i298) == 0x298 ? 1 : -1];
typedef char GUI__GUILogin_off_d2a8[offsetof(GUI::GUILogin, d2a8) == 0x2A8 ? 1 : -1];
typedef char GUI__GUILogin_off_p7[offsetof(GUI::GUILogin, p7) == 0x2B8 ? 1 : -1];
typedef char GUI__GUILogin_off_d2c4[offsetof(GUI::GUILogin, d2c4) == 0x2C4 ? 1 : -1];
typedef char GUI__GUILogin_off_p8[offsetof(GUI::GUILogin, p8) == 0x2D4 ? 1 : -1];
typedef char GUI__GUILogin_off_s2e0[offsetof(GUI::GUILogin, s2e0) == 0x2E0 ? 1 : -1];
typedef char GUI__GUILogin_off_p9[offsetof(GUI::GUILogin, p9) == 0x2F0 ? 1 : -1];
typedef char GUI__GUILogin_off_flag308[offsetof(GUI::GUILogin, flag308) == 0x308 ? 1 : -1];
typedef char GUI__GUILogin_off_flag309[offsetof(GUI::GUILogin, flag309) == 0x309 ? 1 : -1];
typedef char GUI__GUILogin_off_flag30a[offsetof(GUI::GUILogin, flag30a) == 0x30A ? 1 : -1];
typedef char GUILogin_size_check[sizeof(GUI::GUILogin) == 0x30C ? 1 : -1];
