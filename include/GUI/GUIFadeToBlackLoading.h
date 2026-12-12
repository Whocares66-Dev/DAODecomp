#pragma once
#include "NoWinClassMacros.h"
#include "GUI/GUIScene.h"

class FadeCompleteMessage;

namespace GUI
{
// DragonAgeGUISystem allocates 0xC4 bytes at 0x0061563F.
class GUIFadeToBlackLoading : public GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x00728410
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x00728960
    virtual void RegisterClass();                // override slot 2, 0x00728DC0
    virtual void RegisterMessageHandlers();      // override slot 3, 0x00728DB0
    virtual ~GUIFadeToBlackLoading();            // override slot 4, 0x00728440
    virtual void OnShow();                       // override slot 5, 0x007281C0
    GUIFadeToBlackLoading();                     // 0x00728ED0
    GUIFadeToBlackLoading(const GUIFadeToBlackLoading &other) : GUIScene(other)
    {
        fadeComplete = other.fadeComplete;
    }

    bool fadeComplete;  // +0xC0

    bool HandleMessage(const ::FadeCompleteMessage &message);
};
} // namespace GUI
