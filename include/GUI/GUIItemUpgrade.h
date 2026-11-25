#pragma once
// Drafted by tools/gen_headers.py for GUI::GUIItemUpgrade: verify and fix; every line is from what matched files prove.
// sizeof 0xF8 (structs.csv / matched files), 0 virtual slots own, 3 overrides.
#include "GUI/GUIScene.h"
#include <stddef.h>
class ObjectIDArrayAttribute; class UpgradeData;

namespace GUI {
class GUIItemUpgrade : public GUI::GUIScene {
public:
    virtual ~GUIItemUpgrade();  // override slot 4, 0x00730260
    virtual void OnShow();  // override slot 5, 0x00730280
    virtual void Close();  // override slot 6, 0x00730440
    // virtual ~GUIItemUpgrade();  // override slot 2 of the table at +8, 0x00730250 (not declared: secondary table)
    // virtual ~GUIItemUpgrade();  // override slot 1 of the table at +28, 0x00730230 (not declared: secondary table)
    // virtual ~GUIItemUpgrade();  // override slot 0 of the table at +32, 0x00730240 (not declared: secondary table)
    GUIItemUpgrade();  // 0x00730490

    char GUIItemUpgrade_data[4];  // +0xC0, type UpgradeData has no real header yet: bytes
    char pad_00C4[0x18];  // +0xC4 nothing proves a field here
    char attrDC[28];  // +0xDC, type ObjectIDArrayAttribute has no real header yet: bytes
};
}
typedef char GUI__GUIItemUpgrade_off_GUIItemUpgrade_data[offsetof(GUI::GUIItemUpgrade, GUIItemUpgrade_data) == 0xC0 ? 1 : -1];
typedef char GUI__GUIItemUpgrade_off_attrDC[offsetof(GUI::GUIItemUpgrade, attrDC) == 0xDC ? 1 : -1];
typedef char GUI__GUIItemUpgrade_size[sizeof(GUI::GUIItemUpgrade) == 0xF8 ? 1 : -1];
