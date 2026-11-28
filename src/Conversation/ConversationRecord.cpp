#include "ConversationRecord.h"

static __forceinline void RegisterConversationLines(SmartData::SmartObject *object, const ECBase::ECString &name,
                                                    SmartData::IAttribute *member)
{
    unsigned key = Crc32Wide(name.c_str(), name.size());
    object->AddMember(key, member);
    object->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}

// FUNCTION: 0x006F3530
ConversationRecord::ConversationRecord() : attr(ECBase::ECDynArray<ConversationLine *>(0))
{
    RegisterConversationLines(this, L"ConversationLines", &attr);
}

// FUNCTION: 0x006F3650
ConversationRecord::~ConversationRecord()
{
    attr.GetValueAddress()->DestroyAll(0);
}
