#include "ScriptStackValue.h"

static volatile int g_sink;

// the exe folds this trivial body with Stub::ZeroDwords_0_4_8 (0x0041CAF0)
ScriptStackValue::ScriptStackValue()
{
    tag = 0;
    value = 0;
    owner = 0;
}

// From src/Scripting/0x00A2DB10_ScriptStackValue_ScriptStackValue.cpp
// FUNCTION: 0x00A2DB10
void ScriptStackValue::Init(int tag, void *source, CVirtualMachineStack *ownerStack)
{
    this->tag = tag;
    this->owner = ownerStack;
    ownerStack->CopyValue(tag, source, &this->value);
}

// From src/Scripting/0x00A2F7C0_ScriptStackValue_ScriptStackValue.cpp
// FUNCTION: 0x00A2F7C0
ScriptStackValue::~ScriptStackValue()
{
    if (owner != 0)
    {
        owner->FreeCellValue(tag, &value);
    }
}
