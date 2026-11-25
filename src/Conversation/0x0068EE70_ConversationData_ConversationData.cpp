#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

class Response;

// ConversationData has no real header yet (its size is not proven): the members are the ones ~ConversationData
// 0x0068EE70 destroys. It declares no destructor: the compiler-generated one (no vftable stores: the exe stores
// ConversationData's vftables 0x00B0E5A8/0x00B0E598/0x00B0E53C/0x00B0E524 only in its constructors 0x0068FF10,
// 0x006903F0) is emitted here.
class ConversationData : public SmartData::SmartObject {
public:
    ConversationData();
    SmartData::Attribute<ECBase::ECString> npcLine;  // +0x58
    SmartData::Attribute<ECBase::ECString> picture;  // +0x80
    SmartData::Attribute<ECBase::ECDynArray<Response*>, SmartData::IndexedPointerMemberLookup> responses;  // +0xA8 (~Attribute 0x0068ECC0)
    SmartData::Attribute<bool> responsesReady;  // +0xC4
    SmartData::Attribute<bool> hasVO;  // +0xD4
};

// FUNCTION: 0x0068EE70 ConversationData::~ConversationData
void EmitConversationDataDestructor(ConversationData* object)
{
    object->ConversationData::~ConversationData();
}
