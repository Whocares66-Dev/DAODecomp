#include "CVirtualMachineScript.h"

#include "Stub.h"

void operator delete(void *p) throw();

// From src/Scripting/0x00A2CE80_CVirtualMachineScript_CVirtualMachineScript.cpp
// FUNCTION: 0x00A2CE80
CVirtualMachineScript::CVirtualMachineScript()
{

    savedStack = 0;
    savedSp = 0;
    startAddress = 0;
    savedReturnDepth = 0;
    savedLevelBaseDepth = 0;
    for (int i = 0; i < 128; ++i)
        savedReturnAddresses[i] = -1;
    scriptFlags = 0;
    code = 0;
    codeSize = 0;
}

// From src/Scripting/0x00A2CF10_CVirtualMachineScript_ParseHeader.cpp
// FUNCTION: 0x00A2CF10
bool CVirtualMachineScript::ParseHeader(void *resource)
{
    Resources *res = (Resources *)resource;
    int size;
    char *data;
    data = (char *)res->Data();
    size = res->Size();
    int zero = 0;
    if (data == (char *)zero || size < 0xd)
        return false;
    if (data[0] != 'N' || data[1] != 'C' || data[2] != 'S' || data[3] != ' ' || data[4] != 'V' || data[6] != '.')
        return false;
    int version = 0;
    if (data[5] >= '1' && data[5] <= '9')
        version = (data[5] - '0') * 10;
    if (data[7] >= '1' && data[7] <= '9')
        version += data[7] - '0';
    if (version == 10 || data[8] == 'B')
    {
        savedStack = (CVirtualMachineStack *)zero;
        savedSp = zero;
        startAddress = 0xd;
        scriptFlags = zero;
        ((Resources *)&resourceHandle)->operator=(*res);
        code = (unsigned char *)(data + 0xd);
        codeSize = size + 0xd;
        return true;
    }
    return false;
}

// From src/Scripting/0x00A2FE90_CVirtualMachineScript_Clear.cpp
// FUNCTION: 0x00A2FE90
void CVirtualMachineScript::Clear()
{
    CVirtualMachineStack *stack = savedStack;
    if (stack != 0)
    {
        stack->Clear();
        ::operator delete(stack);
        savedStack = 0;
    }
    if (resourceHandle.resource != 0)
    {
        ((Resources *)&resourceHandle)->Release();
    }
    code = 0;
    savedSp = 0;
    scriptFlags = 0;
    codeSize = 0;
    startAddress = 0xd;
}

// From src/Scripting/0x00A2FEF0_CVirtualMachineScript_CVirtualMachineScript.cpp
// FUNCTION: 0x00A2FEF0
CVirtualMachineScript::~CVirtualMachineScript()
{
    Clear();
}
