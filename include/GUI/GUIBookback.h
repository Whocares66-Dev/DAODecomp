#pragma once
#include "NoWinClassMacros.h"
// GUI::GUIBookback. Drafted by tools/gen_headers.py from the matched files;
// offsets checked below.
#include "SmartData/Attribute.h"
#include "GUI/GUIScene.h"
#include <stddef.h>
namespace Messages
{
class ClassInfo;
}
class HideBookBackMessage;
class HideBookFrontMessage;
class ShowBookContentsMessage;
class ShowBookFrontMessage;

namespace GUI
{
class GUIBookback : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo();                                          // override slot 0, 0x00717210
    virtual SmartData::SmartObject *Clone();                                              // override slot 1, 0x007174A0
    virtual void RegisterClass();                                                         // override slot 2, 0x00717560
    virtual void RegisterMessageHandlers();                                               // override slot 3, 0x00717530
    virtual ~GUIBookback();                                                               // override slot 4, 0x00717510
    virtual void OnShow();                                                                // override slot 5, 0x007169D0
    virtual void Close();                                                                 // override slot 6, 0x00717090
    GUIBookback(const GUIBookback &other);                                                // 0x00717240
    GUIBookback();                                                                        // 0x007178B0
    bool HandleMessage_HideBookBackMessage(const ::HideBookBackMessage &message);         // 0x00717120
    bool HandleMessage_HideBookFrontMessage(const ::HideBookFrontMessage &message);       // 0x00717100
    bool HandleMessage_ShowBookContentsMessage(const ::ShowBookContentsMessage &message); // 0x00716A40
    bool HandleMessage_ShowBookFrontMessage(const ::ShowBookFrontMessage &message);       // 0x007170C0
    void RegisterHandler_HideBookBackMessage();                                           // 0x00717420
    void RegisterHandler_HideBookFrontMessage();                                          // 0x007173A0
    void RegisterHandler_ShowBookContentsMessage();                                       // 0x007172A0
    void RegisterHandler_ShowBookFrontMessage();                                          // 0x00717320
    void SetShowBlack(bool show);                                                         // 0x00716A00
    void SetShowContents(bool show);                                                      // 0x00716A20

    SmartData::Attribute<bool> attr0C0; // +0xC0
    SmartData::Attribute<bool> attr0D0; // +0xD0

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::HideBookBackMessage &message);
    bool HandleMessage(const ::HideBookFrontMessage &message);
    bool HandleMessage(const ::ShowBookContentsMessage &message);
    bool HandleMessage(const ::ShowBookFrontMessage &message);
};
} // namespace GUI
typedef char GUI__GUIBookback_off_attr0C0[offsetof(GUI::GUIBookback, attr0C0) == 0xC0 ? 1 : -1];
typedef char GUI__GUIBookback_off_attr0D0[offsetof(GUI::GUIBookback, attr0D0) == 0xD0 ? 1 : -1];
typedef char GUIBookback_size_check[sizeof(GUI::GUIBookback) == 0xE0 ? 1 : -1];
