#pragma once
// sizeof 0xC0; 0 virtual slots of its own, 2 overrides.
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
