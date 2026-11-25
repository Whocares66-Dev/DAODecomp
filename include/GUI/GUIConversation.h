#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GUI::GUIConversation: verify and fix; every line is from what matched files prove.
// sizeof 0xC0 (structs.csv / matched files), 0 virtual slots own, 5 overrides.
#include "GUI/GUIScene.h"
#include <stddef.h>
namespace Messages { class ClassInfo; }

namespace GUI {
class GUIConversation : public GUI::GUIScene {
public:
    virtual Messages::ClassInfo* GetClassInfo();  // override slot 0, 0x007337F0
    virtual SmartData::SmartObject* Clone();  // override slot 1, 0x007338B0
    virtual int RegisterClass();  // override slot 2, 0x00733870
    virtual ~GUIConversation();  // override slot 4, 0x00733820
    virtual void OnShow();  // override slot 5, 0x00733840
    // virtual ~GUIConversation();  // override slot 2 of the table at +8, 0x007337C0 (not declared: secondary table)
    // virtual ~GUIConversation();  // override slot 1 of the table at +28, 0x007337D0 (not declared: secondary table)
    // virtual ~GUIConversation();  // override slot 0 of the table at +32, 0x007337E0 (not declared: secondary table)
    GUIConversation();  // 0x007336E0

};
}
typedef char GUI__GUIConversation_size[sizeof(GUI::GUIConversation) == 0xC0 ? 1 : -1];
