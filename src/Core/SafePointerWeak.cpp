#include "PCH/CorePCH.h"
#include "Renderer/ObjectNodeLightReference.h"
#include "General/SafePointerList.h"
#include "General/SafePointer.h"
#include "General/SafePointerBodies.h"

// From src/Core/0x0046A5C0_General_SafePointerList_ReleaseStrongReference.cpp
// FUNCTION: 0x0046A5C0
template <> int General::SafePointerList<Renderer::ObjectNodeLightReference>::ReleaseStrongReference()
{
    int count = --strongCount;
    if (count == 0)
    {
        delete this;
        return 0;
    }
    return count;
}

// From src/Core/0x0046A5E0_General_SafePointer_MakeWeak.cpp
// FUNCTION: 0x0046A5E0 General::SafePointer<Renderer::ObjectNodeLightReference>::MakeWeak
template void General::SafePointer<Renderer::ObjectNodeLightReference>::MakeWeak();
