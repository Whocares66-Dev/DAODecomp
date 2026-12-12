#pragma once
#include "NoWinClassMacros.h"
#include "GUI/GUIScene.h"

namespace GUI
{
// Clone (0x0072E1D0) allocates 0xC0 bytes and copies the GUIScene base.
class GUIMainMenu : public GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x0072E0E0
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x0072E1D0
    virtual void RegisterClass();                // override slot 2, 0x0072E190
    virtual ~GUIMainMenu();                      // 0x0072E090 (slot 4 deleting destructor: 0x0072E110)
    virtual void OnShow();                       // override slot 5, 0x0072E130
    // The secondary tables reach the deleting destructor through adjustors at
    // 0x0072E0D0 (+0x08), 0x0072E0B0 (+0x1C) and 0x0072E0C0 (+0x20).
    GUIMainMenu(); // 0x0072DFD0
};
} // namespace GUI
