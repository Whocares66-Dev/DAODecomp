#include "ScriptVariableTable.h"

// ScriptVariableTable::~ScriptVariableTable 0x00703480 calls it on byType[0] (one folded body for 20-byte elements)
// FUNCTION: 0x00546870
template<> unsigned int ECBase::ECDynArray<ScriptVariable>::GetSize()
{
    return this->size();
}
