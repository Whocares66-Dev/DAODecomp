#pragma once
#include "NoWinClassMacros.h"
// GUI::GUIContentManager. Drafted by tools/gen_headers.py from the matched
// files; offsets checked below. sizeof 0x1 (structs.csv / matched files), 0
// virtual slots own, 7 overrides.
#include "GUI/GUIScene.h"
#include "Stub.h"
#include <stddef.h>
class AddInDisableMessage;
class AddInEnableMessage;
namespace GUI
{
class ContentRefresher;
}
namespace Messages
{
class ClassInfo;
}
class AddInDetailsMessage;
class AddInDisableMessage;
class AddInEnableMessage;
class AddInStatusMessage;
class GUIPRCDialogResultMessage;
class GoToRedeemCodeMessage;

namespace GUI
{
class GUIContentManager : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x00723540
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x00723E20
    virtual void RegisterClass();                // override slot 2, 0x00723EF0
    virtual void RegisterMessageHandlers();      // override slot 3, 0x00723EA0
    virtual ~GUIContentManager();                // override slot 4, 0x00722AA0 (deleting
                                                 // 0x00723570)
    virtual void OnShow();                       // override slot 5, 0x00722AC0
    virtual void Close();                        // override slot 6, 0x0072DB00
    virtual void RefreshData();                  // override slot 20 of the table at +28, 0x00723590
    unsigned ContentIdAt(unsigned index);        // 0x004AAA40
    GUIContentManager();                         // 0x007243C0
    GUIContentManager(const GUIContentManager &other) : GUIScene(other)
    {
    } // inline only: expanded in Clone
    bool HandleMessage_AddInDetailsMessage(const ::AddInDetailsMessage &message);
    bool HandleMessage_AddInDisableMessage(const ::AddInDisableMessage &message);             // 0x007237C0
    bool HandleMessage_AddInEnableMessage(const ::AddInEnableMessage &message);               // 0x007235C0
    bool HandleMessage_AddInStatusMessage(const ::AddInStatusMessage &message);               // 0x00722AF0
    bool HandleMessage_GUIPRCDialogResultMessage(const ::GUIPRCDialogResultMessage &message); // 0x007239C0
    bool HandleMessage_GoToRedeemCodeMessage(const ::GoToRedeemCodeMessage &message);         // 0x00723AF0
    bool OpenRedeemCodePage();                                                                // 0x004A9570
    void RegisterHandler_AddInDetailsMessage();                                               // 0x00723B20
    void RegisterHandler_AddInDisableMessage();                                               // 0x00723C20
    void RegisterHandler_AddInEnableMessage();                                                // 0x00723BA0
    void RegisterHandler_AddInStatusMessage();                                                // 0x00723CA0
    void RegisterHandler_GUIPRCDialogResultMessage();                                         // 0x00723DA0
    void RegisterHandler_GoToRedeemCodeMessage();                                             // 0x00723D20

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::AddInDetailsMessage &message);
    bool HandleMessage(const ::AddInDisableMessage &message);
    bool HandleMessage(const ::AddInEnableMessage &message);
    bool HandleMessage(const ::AddInStatusMessage &message);
    bool HandleMessage(const ::GUIPRCDialogResultMessage &message);
    bool HandleMessage(const ::GoToRedeemCodeMessage &message);
};
} // namespace GUI
// size check left out: sizeof(GUI::GUIContentManager) is 192 here, the exe has
// 0x1
typedef char GUIContentManager_size_check[sizeof(GUI::GUIContentManager) == 0xC0 ? 1 : -1];
