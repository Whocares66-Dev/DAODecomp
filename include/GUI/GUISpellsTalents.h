#pragma once
#include "GUI/GUIScene.h"

namespace GUI
{
class GUISpellsTalents : public GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x0072FE80
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x00730000
    virtual void RegisterClass();                // override slot 2, 0x0072FED0
    virtual ~GUISpellsTalents();                 // 0x0072FE30 (slot 4 deleting destructor
                                                 // 0x0072FEB0)
    virtual void OnShow();                       // override slot 5, 0x0072FF10
    virtual void Close();                        // override slot 6, folded with GUITactics::Close at 0x0072DB00
    GUISpellsTalents();                          // 0x00730080
};
} // namespace GUI

// Clone allocates 0xC0 bytes, the size of GUIScene.
typedef char GUI__GUISpellsTalents_size[sizeof(GUI::GUISpellsTalents) == 0xC0 ? 1 : -1];
