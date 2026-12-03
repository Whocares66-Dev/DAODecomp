#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GUI::GUIChanters: verify and fix; every
// line is from what matched files prove. sizeof 0xC0 (structs.csv / matched
// files), 0 virtual slots own, 4 overrides.
#include "GUI/GUIScene.h"
#include <stddef.h>
namespace Messages
{
class ClassInfo;
}

namespace GUI
{
class GUIChanters : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x0072DD70
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x0072DE00
    virtual void RegisterClass();                // override slot 2, 0x0072DDC0
    virtual ~GUIChanters();                      // override slot 4, 0x0072DDA0
    // virtual ~GUIChanters();  // override slot 2 of the table at +8, 0x0072DD40
    // (not declared: secondary table) virtual ~GUIChanters();  // override slot 1
    // of the table at +28, 0x0072DD50 (not declared: secondary table) virtual
    // ~GUIChanters();  // override slot 0 of the table at +32, 0x0072DD60 (not
    // declared: secondary table)
    GUIChanters(); // 0x0072DC60
};
} // namespace GUI
typedef char GUI__GUIChanters_size[sizeof(GUI::GUIChanters) == 0xC0 ? 1 : -1];
