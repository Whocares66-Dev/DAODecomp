#pragma once
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"

namespace GUI
{
class HighlightInfo : public SmartData::SmartObject
{
  public:
    virtual ~HighlightInfo(); // 0x0060E9C0, slot 4 points to the deleting destructor at 0x0060EA40
    HighlightInfo(); // 0x0060E840

    SmartData::Attribute<bool> highlight;   // +0x58
    SmartData::Attribute<int> highlightArg; // +0x68
};
} // namespace GUI
