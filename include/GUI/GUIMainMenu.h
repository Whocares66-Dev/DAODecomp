#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GUI::GUIMainMenu: verify and fix; every
// line is from what matched files prove. sizeof 0xC0 (structs.csv / matched
// files), 0 virtual slots own, 5 overrides.
#include "GUI/GUIScene.h"
#include <stddef.h>
namespace Messages
{
class ClassInfo;
}

namespace GUI
{
class GUIMainMenu : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x0072E0E0
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x0072E1D0
    virtual void RegisterClass();                // override slot 2, 0x0072E190
    virtual ~GUIMainMenu();                      // 0x0072E090 (slot 4 deleting destructor: 0x0072E110)
    virtual void OnShow();                       // override slot 5, 0x0072E130
    // virtual ~GUIMainMenu();  // override slot 2 of the table at +8, 0x0072E0D0
    // (not declared: secondary table) virtual ~GUIMainMenu();  // override slot 1
    // of the table at +28, 0x0072E0B0 (not declared: secondary table) virtual
    // ~GUIMainMenu();  // override slot 0 of the table at +32, 0x0072E0C0 (not
    // declared: secondary table)
    GUIMainMenu(); // 0x0072DFD0
};
} // namespace GUI
typedef char GUI__GUIMainMenu_size[sizeof(GUI::GUIMainMenu) == 0xC0 ? 1 : -1];
