#pragma once
#include "NoWinClassMacros.h"
#include "GUI/GUIScene.h"

namespace GUI
{
// Clone (0x0072EFB0) allocates 0xC0 bytes and copies the GUIScene base.
class GUIWorldMap : public GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x0072EEF0
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x0072EFB0
    virtual void RegisterClass();                // override slot 2, 0x0072EF70
    virtual ~GUIWorldMap();                      // 0x0072EDA0 (slot 4 deleting destructor: 0x0072EF20)
    virtual void Close();                        // override slot 6, 0x0072EF40
    // The deleting destructor at 0x0072EF20 also serves the secondary tables through
    // adjustors at 0x0072EEE0 (+0x08), 0x0072EEC0 (+0x1C) and 0x0072EED0 (+0x20).
    GUIWorldMap();         // 0x0072ECE0
    bool PollTravelDone(); // 0x0072EDC0
};
} // namespace GUI
