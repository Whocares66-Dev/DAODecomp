#include "SmartData/SmartObject.h"

class ConversationData : public SmartData::SmartObject {
public:
    static Messages::ClassInfo s_classInfo;
    static Messages::ClassInfo* StaticMessageReceiverType();
};

// FUNCTION: 0x006902A0
Messages::ClassInfo* ConversationData::StaticMessageReceiverType()
{
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())
}
