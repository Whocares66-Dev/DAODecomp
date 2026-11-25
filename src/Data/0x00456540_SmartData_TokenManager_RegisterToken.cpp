#include "SmartData/TokenManager.h"

// FUNCTION: 0x00456540 SmartData::TokenManager::RegisterToken

// The header's inline RegisterToken, emitted out of line as the exe has it.
#pragma inline_depth(0)
void dao_emit_RegisterToken(SmartData::TokenManager* manager, const ECBase::ECString& name, SmartData::SmartObject* object)
{
    manager->RegisterToken(name, object);
}
#pragma inline_depth()
