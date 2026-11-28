#include "ArmyInfo.h"
#include "Gff4/BlockRef.h"

// FUNCTION: 0x006FD0B0
void ArmyInfo::ReadFromSave(void *saveStruct)
{
    Gff4::BlockRef *block = (Gff4::BlockRef *)saveStruct;
    register int zero = 0;
    if (block->block != 0)
    {
        saveStruct = (void *)zero;
        unsigned int stateValue = block->GetUInt16(0x41cd, (short *)&saveStruct);
        int *__restrict statePtr = state.GetValueAddress();
        *statePtr = stateValue;
        saveStruct = (void *)zero;
        unsigned int healthValue = block->GetRawDword(0x41ce, (unsigned int *)&saveStruct);
        *health.GetValueAddress() = healthValue;
        if (block->HasField(0x41cf))
        {
            *(unsigned char *)&saveStruct = zero;
            updated.Set(block->GetUInt8(0x41cf, (unsigned char *)&saveStruct) != 0);
        }
    }
}
