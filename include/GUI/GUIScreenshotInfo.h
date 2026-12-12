#pragma once
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"

namespace GUI
{
// Size 0x1F0. Init registers each attribute by name at 0x00622350.
class GUIScreenshotInfo : public SmartData::SmartObject
{
  public:
    GUIScreenshotInfo();          // 0x00623BC0
    virtual ~GUIScreenshotInfo(); // 0x00623FE0
    void Init(const ECBase::ECString &filenameValue, const ECBase::ECString &titleValue,
              const ECBase::ECString &descriptionValue, const ECBase::ECString &dateValue,
              const ECBase::ECString &heroValue, const ECBase::ECString &heroClassIDValue,
              const ECBase::ECString &statusValue, const ECBase::ECString &typeValue, bool onlineValue,
              bool selectedValue, bool displayValue, bool infoChangedValue); // 0x00622350

    SmartData::Attribute<ECBase::ECString> filename;    // +0x58
    SmartData::Attribute<ECBase::ECString> title;       // +0x80
    SmartData::Attribute<ECBase::ECString> description; // +0xA8
    SmartData::Attribute<ECBase::ECString> date;        // +0xD0
    SmartData::Attribute<ECBase::ECString> hero;        // +0xF8
    SmartData::Attribute<ECBase::ECString> heroClassID; // +0x120
    SmartData::Attribute<ECBase::ECString> status;      // +0x148
    SmartData::Attribute<ECBase::ECString> type;        // +0x170
    SmartData::Attribute<float> aspect;                 // +0x198
    SmartData::Attribute<bool> online;                  // +0x1A8
    SmartData::Attribute<bool> selected;                // +0x1B8
    SmartData::Attribute<bool> display;                 // +0x1C8
    SmartData::Attribute<bool> infoChanged;             // +0x1D8
    int category;                                       // +0x1E8
    bool loaded;                                        // +0x1EC
};
} // namespace GUI
