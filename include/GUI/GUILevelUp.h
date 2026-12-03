#pragma once
#include "NoWinClassMacros.h"
// GUI::GUILevelUp (sizeof 0xC4, the size of GUICharGenBase: Clone 0x00734080
// allocates 0xC4, then the copy constructor).
#include "GUI/GUICharGenBase.h"
#include <stddef.h>
namespace Messages
{
class ClassInfo;
}
class CharGenSelectLevelupClassMessage;
class CharGenStartMessage;

namespace GUI
{
class GUILevelUp : public GUI::GUICharGenBase
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(GUICharGenBase::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x00733AA0
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x00734080
    virtual void RegisterClass();                // override slot 2, 0x00734110
    virtual void RegisterMessageHandlers();      // override slot 3, 0x007340F0
    virtual ~GUILevelUp();                       // override slot 4, 0x00733940
    GUILevelUp(const GUILevelUp &src);           // 0x00733CB0
    GUILevelUp();                                // 0x00734230
    bool HandleMessage_CharGenSelectLevelupClassMessage(
        const ::CharGenSelectLevelupClassMessage &message);                       // 0x00733DD0
    bool HandleMessage_CharGenStartMessage(const ::CharGenStartMessage &message); // 0x00733D10
    void RegisterHandler_CharGenSelectLevelupClassMessage();                      // 0x00733F40
    void RegisterHandler_CharGenStartMessage();                                   // 0x00733E90

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h).
  public:
    bool HandleMessage(const ::CharGenSelectLevelupClassMessage &message);
    bool HandleMessage(const ::CharGenStartMessage &message);
};
} // namespace GUI
typedef char GUI__GUILevelUp_size[sizeof(GUI::GUILevelUp) == 0xC4 ? 1 : -1];
