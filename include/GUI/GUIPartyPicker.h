#pragma once
#include "NoWinClassMacros.h"
#include "GUI/GUIScene.h"

namespace GUI
{
// Clone allocates 0xC4 bytes and copies the pause state after the GUIScene base.
class GUIPartyPicker : public GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
    GUIPartyPicker(); // 0x0072B3F0

    virtual Messages::ClassInfo *GetClassInfo(); // slot 0, 0x0072B500
    virtual SmartData::SmartObject *Clone();     // slot 1, 0x0072B600
    virtual void RegisterClass();                // slot 2, 0x0072B570
    virtual ~GUIPartyPicker();                   // slot 4, 0x0072B530, body 0x0072B4B0
    virtual void OnShow();                       // slot 5, 0x0072B5B0
    virtual void Close();                        // slot 6, 0x0072B550

    bool wasPaused; // +0xC0
};
} // namespace GUI
