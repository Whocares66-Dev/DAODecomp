#include "CVirtualMachine.h"
#include "CVirtualMachineCmdImplementer.h"

// FUNCTION: 0x00A31D00
int CVirtualMachine::RunLoadedScript(int param, char keep)
{
    int count = stack.GetDword_0x0();
    int chunk = 0;
    int savedDepth = returnDepth;
    returnType = 0;
    returnValue = 0;
    balancedRun = 1;
    if (keep == 0) {
        PushReturnAddress(-1);
    }
    int localParam = param;
    chunk = RunScriptChunk(&localParam, scripts[nestingLevel].code, scripts[nestingLevel].codeSize, 0);
    profiling = 0;
    if (chunk < 0 || (balancedRun == 1 && levelBaseDepth != returnDepth)) {
        ECBase::ECString name(scripts[nestingLevel].name);
        implementer->ReportError(&name, -chunk);
        if (stack.sp > count) {
            stack.Truncate(count);
        } else {
            stack.sp = count;
        }
        returnDepth = savedDepth;
    }
    if (balancedRun == 0) {
        if (stack.sp > count) {
            stack.Truncate(count);
        } else {
            stack.sp = count;
        }
        returnDepth = savedDepth;
    }
    return chunk;
}
