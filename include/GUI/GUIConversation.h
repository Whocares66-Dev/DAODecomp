#pragma once
#include "NoWinClassMacros.h"
// sizeof 0xC0 (structs.csv / matched files), 0 virtual slots own, 5 overrides.
#include "GUI/GUIScene.h"

namespace GUI
{
class GUIConversation : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x007337F0
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x007338B0
    virtual void RegisterClass();                // override slot 2, 0x00733870
    virtual ~GUIConversation();                  // override slot 4, 0x007337A0 (deleting
                                                 // destructor 0x00733820)
    virtual void OnShow();                       // override slot 5, 0x00733840
    GUIConversation();                           // 0x007336E0
};
} // namespace GUI
