#include "CScriptEvent.h"
#include "Command.h"  // verified class header (tools/adopt.py)
#include "CScriptLocation.h"  // verified class header (tools/adopt.py)




#include "CVirtualMachineCommands.h"

// FUNCTION: 0x00652CF0
int CVirtualMachineCommands::CompareGameDefinedStructure(int type, void* a, void* b)
{
    if (a != 0 && b != 0) {
        if (type == 0) {
            return ((CScriptEvent*)a)->Equals(b);
        }
        if (type == 1) {
            return (unsigned char)((CScriptLocation*)a)->Equals((const CScriptLocation*)b);
        }
        if (type == 2) {
            return ((Command*)a)->operator==(*(const Command*)b);
        }
        if (type == 3) {
            return *(int*)((char*)a + 0x20) == *(int*)((char*)b + 0x20);
        }
        if (type == 4) {
            return *(int*)((char*)a + 0x20) == *(int*)((char*)b + 0x20);
        }
        if (type == 5) {
            return a == b;
        }
    }
    return 0;
}
