#pragma once
#include "NoWinClassMacros.h"
#include "GUI/GUIScene.h"

class CancelPurchaseMessage;
class ConfirmPurchaseMessage;

namespace GUI
{
// Clone (0x00724BF0) allocates 0xC0 bytes for the inherited GUIScene.
class GUIPurchaseConfirm : public GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x00724980
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x00724BF0
    virtual void RegisterClass();                // override slot 2, 0x00724C90
    virtual void RegisterMessageHandlers();      // override slot 3, 0x00724C70
    virtual ~GUIPurchaseConfirm();               // override slot 4, 0x007249B0
    virtual void OnShow();                       // override slot 5, 0x007249D0
    GUIPurchaseConfirm();                        // 0x00724E60

    bool HandleMessage(const ::CancelPurchaseMessage &message);
    bool HandleMessage(const ::ConfirmPurchaseMessage &message);
};
} // namespace GUI
