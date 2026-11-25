#include "SmartData/Attribute.h"

// FUNCTION: 0x004564F0 SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int>>,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::AddNamedMember

// The header's inline AddNamedMember, emitted out of line as the exe has it.
#pragma inline_depth(0)
void dao_emit_AddNamedMember(SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* table,
                             const ECBase::ECString& name, SmartData::IAttribute* member)
{
    table->AddNamedMember(name, member);
}
#pragma inline_depth()
