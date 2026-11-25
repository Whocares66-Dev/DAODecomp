#include "CVirtualMachine.h"
#include "ScriptCache.h"

// FUNCTION: 0x00A2FF60
CVirtualMachine::CVirtualMachine(ECBase::ECString* scriptPath, ECBase::ECString* secondName, ECBase::ECString* thirdName)
    : stringScratch(0)
{
    variableNames = 0;
    nestingLevel = -1;
    implementer = 0;
    compiledExtension = *scriptPath;
    sourceExtension = *secondName;
    debugExtension = *thirdName;
    stack.Clear();
    stack.owner = this;
    debuggerBreakRequested = 0;
    profiling = 0;
    scriptCache = new ScriptCache(scriptPath);
}
