#pragma once
// Drafted by tools/gen_headers.py for GUI::GUITooltips: verify and fix; every
// line is from what matched files prove. sizeof 0x1C8 (structs.csv / matched
// files), 0 virtual slots own, 1 overrides.
#include "GUI/GUIScene.h"
#include <stddef.h>

namespace GUI
{
class GUITooltips : public GUI::GUIScene
{
  public:
    virtual ~GUITooltips(); // override slot 4, 0x00725B10
    // virtual ~GUITooltips();  // override slot 2 of the table at +8, 0x00725400
    // (not declared: secondary table) virtual ~GUITooltips();  // override slot 1
    // of the table at +28, 0x007253E0 (not declared: secondary table) virtual
    // ~GUITooltips();  // override slot 0 of the table at +32, 0x007253F0 (not
    // declared: secondary table)
    GUITooltips(); // 0x00725410

    SmartData::Attribute<ECBase::ECString> unkC0;  // +0xC0
    SmartData::Attribute<ECBase::ECString> unkE8;  // +0xE8
    SmartData::Attribute<ECBase::ECString> unk110; // +0x110
    SmartData::Attribute<int> unk138;              // +0x138
    SmartData::Attribute<int> unk148;              // +0x148
    SmartData::Attribute<int> unk158;              // +0x158
    SmartData::Attribute<float> unk168;            // +0x168
    SmartData::Attribute<float> unk178;            // +0x178
    SmartData::Attribute<float> unk188;            // +0x188
    SmartData::Attribute<float> unk198;            // +0x198
    SmartData::Attribute<float> unk1A8;            // +0x1A8
    SmartData::Attribute<float> unk1B8;            // +0x1B8
};
} // namespace GUI
typedef char GUI__GUITooltips_off_unkC0[offsetof(GUI::GUITooltips, unkC0) == 0xC0 ? 1 : -1];
typedef char GUI__GUITooltips_off_unkE8[offsetof(GUI::GUITooltips, unkE8) == 0xE8 ? 1 : -1];
typedef char GUI__GUITooltips_off_unk110[offsetof(GUI::GUITooltips, unk110) == 0x110 ? 1 : -1];
typedef char GUI__GUITooltips_off_unk138[offsetof(GUI::GUITooltips, unk138) == 0x138 ? 1 : -1];
typedef char GUI__GUITooltips_off_unk148[offsetof(GUI::GUITooltips, unk148) == 0x148 ? 1 : -1];
typedef char GUI__GUITooltips_off_unk158[offsetof(GUI::GUITooltips, unk158) == 0x158 ? 1 : -1];
typedef char GUI__GUITooltips_off_unk168[offsetof(GUI::GUITooltips, unk168) == 0x168 ? 1 : -1];
typedef char GUI__GUITooltips_off_unk178[offsetof(GUI::GUITooltips, unk178) == 0x178 ? 1 : -1];
typedef char GUI__GUITooltips_off_unk188[offsetof(GUI::GUITooltips, unk188) == 0x188 ? 1 : -1];
typedef char GUI__GUITooltips_off_unk198[offsetof(GUI::GUITooltips, unk198) == 0x198 ? 1 : -1];
typedef char GUI__GUITooltips_off_unk1A8[offsetof(GUI::GUITooltips, unk1A8) == 0x1A8 ? 1 : -1];
typedef char GUI__GUITooltips_off_unk1B8[offsetof(GUI::GUITooltips, unk1B8) == 0x1B8 ? 1 : -1];
typedef char GUI__GUITooltips_size[sizeof(GUI::GUITooltips) == 0x1C8 ? 1 : -1];
