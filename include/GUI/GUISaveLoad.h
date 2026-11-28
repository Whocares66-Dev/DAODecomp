#pragma once
// Drafted by tools/gen_headers.py for GUI::GUISaveLoad: verify and fix; every
// line is from what matched files prove. sizeof 0xC0 (structs.csv / matched
// files), 0 virtual slots own, 2 overrides.
#include "GUI/GUIScene.h"
#include <stddef.h>

namespace GUI
{
class GUISaveLoad : public GUI::GUIScene
{
  public:
    virtual ~GUISaveLoad(); // override slot 4, 0x0072DF90
    virtual void Close();   // override slot 6, 0x0072DFB0
    // virtual ~GUISaveLoad();  // override slot 2 of the table at +8, 0x0072DF80
    // (not declared: secondary table) virtual ~GUISaveLoad();  // override slot 1
    // of the table at +28, 0x0072DF60 (not declared: secondary table) virtual
    // ~GUISaveLoad();  // override slot 0 of the table at +32, 0x0072DF70 (not
    // declared: secondary table)
    GUISaveLoad(); // 0x0072DE80
};
} // namespace GUI
typedef char GUI__GUISaveLoad_size[sizeof(GUI::GUISaveLoad) == 0xC0 ? 1 : -1];
