#include "EC/ModelPlacementArray.h"
#include "EC/ModelPlacement.h"

// From src/World/0x005380D0_EC_ModelPlacementArray_GetAt.cpp
// FUNCTION: 0x005380D0
void *EC::ModelPlacementArray::GetAt(int index)
{
    return (char *)base + index * 0x140;
}

// From src/World/0x005D2120_EC_ModelPlacementArray_Data.cpp
// FUNCTION: 0x005D2120
void *EC::ModelPlacementArray::Data()
{
    if (count == 0)
    {
        return 0;
    }
    return base;
}

// From src/World/0x005D3560_EC_ModelPlacementArray_SetSize.cpp
// FUNCTION: 0x005D3560
void EC::ModelPlacementArray::SetSize(unsigned int count)
{
    if (count == 0)
    {
        if (base != 0)
        {
            delete[] base;
            base = 0;
            unk8 = 0;
        }
    }
    else if (count > (unsigned int)unk8)
    {
        SetCapacity(count);
    }
    unk4 = count;
}
