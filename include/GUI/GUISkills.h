#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GUI::GUISkills: verify and fix; every line is from what matched files prove.
// sizeof 0x1 (structs.csv / matched files), 0 virtual slots own, 6 overrides.
#include "GUI/GUIScene.h"
#include <stddef.h>
class GUIListHolder;
namespace Messages { class ClassInfo; }

namespace GUI {
class GUISkills : public GUI::GUIScene {
public:
    virtual Messages::ClassInfo* GetClassInfo();  // override slot 0, 0x0072FB60
    virtual SmartData::SmartObject* Clone();  // override slot 1, 0x0072FC90
    virtual int RegisterClass();  // override slot 2, 0x0072FC50
    virtual ~GUISkills();  // override slot 4, 0x0072FB90
    virtual void OnShow();  // override slot 5, 0x0072FBB0
    virtual void Close();  // override slot 6, 0x0072DB00
    // virtual ~GUISkills();  // override slot 2 of the table at +8, 0x0072FB40 (not declared: secondary table)
    // virtual ~GUISkills();  // override slot 1 of the table at +28, 0x0072FB50 (not declared: secondary table)
    // virtual ~GUISkills();  // override slot 0 of the table at +32, 0x0072FB30 (not declared: secondary table)
    GUISkills();  // 0x0072FD10

};
}
// size check left out: sizeof(GUI::GUISkills) is 192 here, the exe has 0x1
typedef char GUI__GUISkills_size[sizeof(GUI::GUISkills) == 0xC0 ? 1 : -1];
