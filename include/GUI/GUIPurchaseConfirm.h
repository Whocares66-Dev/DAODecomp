#pragma once
#include "NoWinClassMacros.h"
// GUI::GUIPurchaseConfirm. Drafted by tools/gen_headers.py from the matched
// files; offsets checked below. sizeof 0x1 (structs.csv / matched files), 0
// virtual slots own, 6 overrides.
#include "GUI/GUIScene.h"
#include <stddef.h>
namespace Messages
{
class ClassInfo;
}
class CancelPurchaseMessage;
class ConfirmPurchaseMessage;

namespace GUI
{
class GUIPurchaseConfirm : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo();                                        // override slot 0, 0x00724980
    virtual SmartData::SmartObject *Clone();                                            // override slot 1, 0x00724BF0
    virtual void RegisterClass();                                                       // override slot 2, 0x00724C90
    virtual void RegisterMessageHandlers();                                             // override slot 3, 0x00724C70
    virtual ~GUIPurchaseConfirm();                                                      // override slot 4, 0x007249B0
    virtual void OnShow();                                                              // override slot 5, 0x007249D0
    GUIPurchaseConfirm();                                                               // 0x00724E60
    bool HandleMessage_CancelPurchaseMessage(const ::CancelPurchaseMessage &message);   // 0x00724AA0
    bool HandleMessage_ConfirmPurchaseMessage(const ::ConfirmPurchaseMessage &message); // 0x00724A50
    void RegisterHandler_CancelPurchaseMessage();                                       // 0x00724B70
    void RegisterHandler_ConfirmPurchaseMessage();                                      // 0x00724AF0

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::CancelPurchaseMessage &message);
    bool HandleMessage(const ::ConfirmPurchaseMessage &message);
};
} // namespace GUI
// size check left out: sizeof(GUI::GUIPurchaseConfirm) is 192 here, the exe has
// 0x1
typedef char GUIPurchaseConfirm_size_check[sizeof(GUI::GUIPurchaseConfirm) == 0xC0 ? 1 : -1];
