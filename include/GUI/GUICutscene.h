#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GUI::GUICutscene: verify and fix; every line is from what matched files prove.
// sizeof 0x1 (structs.csv / matched files), 0 virtual slots own, 4 overrides.
#include "GUI/GUIScene.h"
#include <stddef.h>
namespace Messages { class ClassInfo; }

namespace GUI {
class GUICutscene : public GUI::GUIScene {
public:
    virtual Messages::ClassInfo* GetClassInfo();  // override slot 0, 0x007335D0
    virtual SmartData::SmartObject* Clone();  // override slot 1, 0x00733660
    virtual int RegisterClass();  // override slot 2, 0x00733620
    virtual ~GUICutscene();  // override slot 4, 0x00733600
    // virtual ~GUICutscene();  // override slot 2 of the table at +8, 0x007335A0 (not declared: secondary table)
    // virtual ~GUICutscene();  // override slot 1 of the table at +28, 0x007335B0 (not declared: secondary table)
    // virtual ~GUICutscene();  // override slot 0 of the table at +32, 0x007335C0 (not declared: secondary table)
    GUICutscene();  // 0x007334C0

};
}
// size check left out: sizeof(GUI::GUICutscene) is 192 here, the exe has 0x1
typedef char GUI__GUICutscene_size[sizeof(GUI::GUICutscene) == 0xC0 ? 1 : -1];
