#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GUI::GUITactics: verify and fix; every line is from what matched files prove.
// sizeof 0xC4 (structs.csv / matched files), 0 virtual slots own, 6 overrides.
#include "GUI/GUIScene.h"
#include <stddef.h>
namespace Messages { class ClassInfo; }

namespace GUI {
class GUITactics : public GUI::GUIScene {
public:
    virtual Messages::ClassInfo* GetClassInfo();  // override slot 0, 0x0072DB40
    virtual SmartData::SmartObject* Clone();  // override slot 1, 0x0072DBD0
    virtual int RegisterClass();  // override slot 2, 0x0072DB90
    virtual ~GUITactics();  // override slot 4, 0x0072DB70
    virtual void OnShow();  // override slot 5, 0x0072DAE0
    virtual void Close();  // override slot 6, 0x0072DB00
    // virtual ~GUITactics();  // override slot 2 of the table at +8, 0x0072DB30 (not declared: secondary table)
    // virtual ~GUITactics();  // override slot 1 of the table at +28, 0x0072DB10 (not declared: secondary table)
    // virtual ~GUITactics();  // override slot 0 of the table at +32, 0x0072DB20 (not declared: secondary table)
    GUITactics();  // 0x0072DA00

    unsigned int showCount;  // +0xC0
};
}
typedef char GUI__GUITactics_off_showCount[offsetof(GUI::GUITactics, showCount) == 0xC0 ? 1 : -1];
typedef char GUI__GUITactics_size[sizeof(GUI::GUITactics) == 0xC4 ? 1 : -1];
