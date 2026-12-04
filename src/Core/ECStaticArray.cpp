#include "Math/Vector3f.h"
#include "FixedArray.h"
#include "Pathfinding/AreaGridMap.h"
#include "ECMemory/ECMemory.h"

// FUNCTION: 0x00451950 Vector3f::Vector3f

// FUNCTION: 0x00652550 FixedArray<float>::At
extern __declspec(selectany) float *(FixedArray<float>::*const g_floatArrayAt)(unsigned int) const =
    &FixedArray<float>::At;

// FUNCTION: 0x0074BF00
template <> FixedArray<Math::Vector4f>::FixedArray(unsigned int size)
{
    data = 0;
    count = size;
    if (size > 0)
    {
        data = new Vector3f[size];
    }
}

// FUNCTION: 0x0074D470
template <> void FixedArray<Pathfinding::AreaGridEntry *>::DeleteElements()
{
    for (unsigned int i = 0; i < count; ++i)
    {
        Pathfinding::AreaGridEntry *e = Data()[i];
        if (e != 0)
        {
            e->~AreaGridEntry();
            ECMemory::Free(e);
        }
        Data()[i] = 0;
    }
}
