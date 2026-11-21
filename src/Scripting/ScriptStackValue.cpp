#include "../../include/ScriptStackValue.h"

static volatile int g_sink;

__declspec(noinline) void CVirtualMachineStack::CopyValue(int tag, void* source, void* destination) {
    g_sink = tag;
}

// From src/Scripting/0x00A2DB10_ScriptStackValue_ScriptStackValue.cpp
// FUNCTION: 0x00A2DB10
void ScriptStackValue::Init(int tag, void* source, CVirtualMachineStack* ownerStack)
{
    this->tag = tag;
    this->owner = ownerStack;
    ownerStack->CopyValue(tag, source, &this->value);
}

// From src/Scripting/0x00A2F7C0_ScriptStackValue_ScriptStackValue.cpp
// FUNCTION: 0x00A2F7C0
ScriptStackValue::~ScriptStackValue()
{
    if (owner != 0) {
        owner->FreeCellValue(tag, &value);
    }
}
