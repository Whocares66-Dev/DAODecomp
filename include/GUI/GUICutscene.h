#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GUI::GUICutscene: verify and fix; every
// line is from what matched files prove. Size 0xC0, as allocated by Clone at
// 0x00733660.
#include "GUI/GUIScene.h"
#include <stddef.h>
namespace Messages
{
class ClassInfo;
}

namespace GUI
{
class GUICutscene : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x007335D0
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x00733660
    virtual void RegisterClass();                // override slot 2, 0x00733620
    virtual ~GUICutscene();                      // 0x00733580 (slot 4 deleting destructor: 0x00733600)
    // virtual ~GUICutscene();  // override slot 2 of the table at +8, 0x007335A0
    // (not declared: secondary table) virtual ~GUICutscene();  // override slot 1
    // of the table at +28, 0x007335B0 (not declared: secondary table) virtual
    // ~GUICutscene();  // override slot 0 of the table at +32, 0x007335C0 (not
    // declared: secondary table)
    GUICutscene(); // 0x007334C0
};
} // namespace GUI
typedef char GUI__GUICutscene_size[sizeof(GUI::GUICutscene) == 0xC0 ? 1 : -1];
