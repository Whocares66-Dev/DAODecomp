#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GUI::GUIWorldMap: verify and fix; every line is from what matched files prove.
// sizeof 0x1 (structs.csv / matched files), 0 virtual slots own, 5 overrides.
#include "GUI/GUIScene.h"
#include <stddef.h>
namespace Messages { class ClassInfo; }

namespace GUI {
class GUIWorldMap : public GUI::GUIScene {
public:
    virtual Messages::ClassInfo* GetClassInfo();  // override slot 0, 0x0072EEF0
    virtual SmartData::SmartObject* Clone();  // override slot 1, 0x0072EFB0
    virtual int RegisterClass();  // override slot 2, 0x0072EF70
    virtual ~GUIWorldMap();  // override slot 4, 0x0072EF20
    virtual void Close();  // override slot 6, 0x0072EF40
    // virtual ~GUIWorldMap();  // override slot 2 of the table at +8, 0x0072EEE0 (not declared: secondary table)
    // virtual ~GUIWorldMap();  // override slot 1 of the table at +28, 0x0072EEC0 (not declared: secondary table)
    // virtual ~GUIWorldMap();  // override slot 0 of the table at +32, 0x0072EED0 (not declared: secondary table)
    GUIWorldMap();  // 0x0072ECE0
    static bool PollTravelDone();  // 0x0072EDC0

};
}
// size check left out: sizeof(GUI::GUIWorldMap) is 192 here, the exe has 0x1
typedef char GUI__GUIWorldMap_size[sizeof(GUI::GUIWorldMap) == 0xC0 ? 1 : -1];
