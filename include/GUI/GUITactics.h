#pragma once
#include "NoWinClassMacros.h"
// sizeof 0xC4 (structs.csv / matched files), 0 virtual slots own, 6 overrides.
#include "GUI/GUIScene.h"

namespace GUI
{
class GUITactics : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x0072DB40
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x0072DBD0
    virtual void RegisterClass();                // override slot 2, 0x0072DB90
    virtual ~GUITactics();                       // override slot 4, 0x0072DAC0 (deleting destructor
                                                 // 0x0072DB70)
    virtual void OnShow();                       // override slot 5, 0x0072DAE0
    virtual void Close();                        // override slot 6, 0x0072DB00
    GUITactics();                                // 0x0072DA00

    unsigned int showCount; // +0xC0
};
} // namespace GUI
