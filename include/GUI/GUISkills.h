#pragma once
#include "NoWinClassMacros.h"
#include "GUI/GUIScene.h"

namespace GUI
{
class GUISkills : public GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    GUISkills();                                 // 0x0072FD10
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x0072FB60
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x0072FC90
    virtual void RegisterClass();                // override slot 2, 0x0072FC50
    virtual ~GUISkills();                        // 0x0072FB10 (slot 4 deleting destructor at 0x0072FB90)
    virtual void OnShow();                       // override slot 5, 0x0072FBB0
    virtual void Close();                        // override slot 6, 0x0072DB00
};
} // namespace GUI
// Clone at 0x0072FC90 allocates 0xC0 bytes.
typedef char GUI__GUISkills_size[sizeof(GUI::GUISkills) == 0xC0 ? 1 : -1];
