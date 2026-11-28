#pragma once
#include "NoWinClassMacros.h"
// GUI::GUICharGenBase. Drafted by tools/gen_headers.py from the matched files;
// offsets checked below.
#include "GUI/GUIScene.h"
#include <stddef.h>
namespace Messages
{
class ClassInfo;
}
class AutoLevelUpMessage;
class CharGenAssignAbilityMessage;
class CharGenAssignAttributeMessage;
class CharGenEndMessage;
class ResetMessage;

namespace GUI
{
class GUICharGenBase : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo();                                // override slot 0, 0x00733C60
    virtual SmartData::SmartObject *Clone();                                    // override slot 1, 0x00733FF0
    virtual int RegisterClass();                                                // override slot 2, 0x00733BF0
    virtual void RegisterMessageHandlers();                                     // override slot 3, 0x007FD2E0
    virtual void OnShow();                                                      // override slot 5, 0x0072B2A0
    virtual void Close();                                                       // override slot 6, 0x0072DB00
    GUICharGenBase(const ECBase::ECString &name, int behaviourMask);            // 0x007FD930
    bool HandleMessage_AutoLevelUpMessage(const ::AutoLevelUpMessage &message); // 0x007FCF60
    bool HandleMessage_CharGenAssignAbilityMessage(const ::CharGenAssignAbilityMessage &message);     // 0x007FCE60
    bool HandleMessage_CharGenAssignAttributeMessage(const ::CharGenAssignAttributeMessage &message); // 0x007FCD90
    bool HandleMessage_CharGenEndMessage(const ::CharGenEndMessage &message);                         // 0x007FCA90
    bool HandleMessage_ResetMessage(const ::ResetMessage &message);                                   // 0x007FC540
    void RegisterHandler_AutoLevelUpMessage();                                                        // 0x007FD250
    void RegisterHandler_CharGenAssignAbilityMessage();                                               // 0x007FD1C0
    void RegisterHandler_CharGenAssignAttributeMessage();                                             // 0x007FD130
    void RegisterHandler_CharGenEndMessage();                                                         // 0x007FD0A0
    void RegisterHandler_ResetMessage();                                                              // 0x007FD010

    int field0xC0; // +0xC0

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::AutoLevelUpMessage &message);
    bool HandleMessage(const ::CharGenAssignAbilityMessage &message);
    bool HandleMessage(const ::CharGenAssignAttributeMessage &message);
    bool HandleMessage(const ::CharGenEndMessage &message);
    bool HandleMessage(const ::ResetMessage &message);
};
} // namespace GUI
typedef char GUI__GUICharGenBase_off_field0xC0[offsetof(GUI::GUICharGenBase, field0xC0) == 0xC0 ? 1 : -1];
typedef char GUICharGenBase_size_check[sizeof(GUI::GUICharGenBase) == 0xC4 ? 1 : -1];
