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

    SmartData::Attribute<ECBase::ECString> tooltipText;     // +0xC0
    SmartData::Attribute<ECBase::ECString> tooltipCompare0; // +0xE8
    SmartData::Attribute<ECBase::ECString> tooltipCompare1; // +0x110
    SmartData::Attribute<int> tooltipType;                  // +0x138
    SmartData::Attribute<int> hostAnchor;                   // +0x148
    SmartData::Attribute<int> tooltipAnchor;                // +0x158
    SmartData::Attribute<float> minTooltipWidth;            // +0x168
    SmartData::Attribute<float> maxTooltipWidth;            // +0x178
    SmartData::Attribute<float> hostX;                      // +0x188
    SmartData::Attribute<float> hostY;                      // +0x198
    SmartData::Attribute<float> hostWidth;                  // +0x1A8
    SmartData::Attribute<float> hostHeight;                 // +0x1B8
};
} // namespace GUI
