#pragma once
#include "NoWinClassMacros.h"
#include "GUI/GUIScene.h"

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
    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x00723540
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x00723E20
    virtual void RegisterClass();                // override slot 2, 0x00723EF0
    virtual void RegisterMessageHandlers();      // override slot 3, 0x00723EA0
    virtual ~GUIContentManager();                // override slot 4, 0x00722AA0 (deleting
                                                 // 0x00723570)
    virtual void OnShow();                       // override slot 5, 0x00722AC0
    virtual void Close();                        // override slot 6, 0x0072DB00
    virtual void RefreshData();                  // override slot 20 of the table at +28, 0x00723590
    GUIContentManager();                         // 0x007243C0
    GUIContentManager(const GUIContentManager &other) : GUIScene(other)
    {
    } // inline only: expanded in Clone

    bool HandleMessage(const ::AddInDetailsMessage &message);
    bool HandleMessage(const ::AddInDisableMessage &message);
    bool HandleMessage(const ::AddInEnableMessage &message);
    bool HandleMessage(const ::AddInStatusMessage &message);
    bool HandleMessage(const ::GUIPRCDialogResultMessage &message);
    bool HandleMessage(const ::GoToRedeemCodeMessage &message);
};
} // namespace GUI
