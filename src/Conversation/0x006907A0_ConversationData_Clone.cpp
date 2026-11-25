#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
class ConversationData : public SmartData::SmartObject {
public:
    int pad1[(0xE8 - 0x58) / 4];
    ConversationData(const ConversationData& other);
    SmartData::SmartObject* Clone();
};

// FUNCTION: 0x006907A0
SmartData::SmartObject* ConversationData::Clone()
{
    ConversationData* p = new ConversationData(*this);
    return p;
}
