#pragma once
// sizeof 0xA0 (structs.csv / matched files), 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <stddef.h>

class PlotTip : public SmartData::SmartObject {
public:
    virtual ~PlotTip();  // override slot 4, 0x006ECC20
    // virtual ~PlotTip();  // override slot 2 of the table at +8, 0x006ECB90 (not declared: secondary table)
    // virtual ~PlotTip();  // override slot 1 of the table at +28, 0x006ECB70 (not declared: secondary table)
    // virtual ~PlotTip();  // override slot 0 of the table at +32, 0x006ECB80 (not declared: secondary table)
    PlotTip(void* tip, unsigned int objectId, bool active);  // 0x006EC9B0

    SmartData::Attribute<unsigned int> object;  // +0x58 structs.csv
    SmartData::Attribute<ECBase::ECString> tooltip;  // +0x68 structs.csv
    SmartData::Attribute<bool> activeQuest;  // +0x90 structs.csv
};
typedef char PlotTip_off_object[offsetof(PlotTip, object) == 0x58 ? 1 : -1];
typedef char PlotTip_off_tooltip[offsetof(PlotTip, tooltip) == 0x68 ? 1 : -1];
typedef char PlotTip_off_activeQuest[offsetof(PlotTip, activeQuest) == 0x90 ? 1 : -1];
typedef char PlotTip_size[sizeof(PlotTip) == 0xA0 ? 1 : -1];
