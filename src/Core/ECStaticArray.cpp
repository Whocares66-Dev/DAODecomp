#include "Math/Vector3f.h"
#include "ECBase/ECStaticArray.h"
#include "Pathfinding/AreaGridMap.h"
#include "ECMemory/ECMemory.h"

// FUNCTION: 0x00451950 Vector3f::Vector3f

// FUNCTION: 0x00652550 ECBase::ECStaticArray<float>::At
extern __declspec(selectany) float &(ECBase::ECStaticArray<float>::*const g_floatArrayAt)(unsigned int) =
    &ECBase::ECStaticArray<float>::At;

// FUNCTION: 0x0074BF00
ECBase::ECStaticArray<Math::Vector4f>::ECStaticArray(unsigned int size)
{
    data = 0;
    count = size;
    if (size > 0)
    {
        data = new Vector3f[size];
    }
}

// FUNCTION: 0x0074D470
template <> void ECBase::ECStaticArray<Pathfinding::AreaGridEntry *>::DeleteElements()
{
    for (unsigned int i = 0; i < count; ++i)
    {
        Pathfinding::AreaGridEntry *e = data[i];
        if (e != 0)
        {
            e->~AreaGridEntry();
            ECMemory::Free(e);
        }
        data[i] = 0;
    }
}
