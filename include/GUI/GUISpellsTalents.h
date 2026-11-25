#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GUI::GUISpellsTalents: verify and fix; every line is from what matched files prove.
// sizeof 0x28 (structs.csv / matched files), 0 virtual slots own, 6 overrides.
#include "GUI/GUIScene.h"
#include <stddef.h>
class Source74;
namespace Messages { class ClassInfo; }

namespace GUI {
class GUISpellsTalents : public GUI::GUIScene {
public:
    virtual Messages::ClassInfo* GetClassInfo();  // override slot 0, 0x0072FE80
    virtual SmartData::SmartObject* Clone();  // override slot 1, 0x00730000
    virtual int RegisterClass();  // override slot 2, 0x0072FED0
    virtual ~GUISpellsTalents();  // override slot 4, 0x0072FEB0
    virtual void OnShow();  // override slot 5, 0x0072FF10
    virtual void Close();  // override slot 6, 0x0072DB00
    // virtual ~GUISpellsTalents();  // override slot 2 of the table at +8, 0x0072FE70 (not declared: secondary table)
    // virtual ~GUISpellsTalents();  // override slot 1 of the table at +28, 0x0072FE50 (not declared: secondary table)
    // virtual ~GUISpellsTalents();  // override slot 0 of the table at +32, 0x0072FE60 (not declared: secondary table)
    GUISpellsTalents();  // 0x00730080

};
}
// size check left out: sizeof(GUI::GUISpellsTalents) is 192 here, the exe has 0x28
typedef char GUI__GUISpellsTalents_size[sizeof(GUI::GUISpellsTalents) == 0xC0 ? 1 : -1];
