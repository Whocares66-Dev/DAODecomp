#include "PCH/CorePCH.h"
#include "Renderer/ObjectNodeLightReference.h"
#include "General/SafePointer.h"
#include "General/SafePointerBodies.h"

// FUNCTION: 0x004629E0 General::SafePointer<Renderer::ObjectNodeLightReference>::SafePointer
template General::SafePointer<Renderer::ObjectNodeLightReference>::SafePointer(
    const General::SafePointer<Renderer::ObjectNodeLightReference> &);

// FUNCTION: 0x00462A10 General::SafePointer<Renderer::ObjectNodeLightReference>::operator=
template General::SafePointer<Renderer::ObjectNodeLightReference> &General::SafePointer<
    Renderer::ObjectNodeLightReference>::operator=(const General::SafePointer<Renderer::ObjectNodeLightReference> &);

// FUNCTION: 0x00462CC0 General::SafePointer<Renderer::ObjectNodeLightReference>::SafePointer
template General::SafePointer<Renderer::ObjectNodeLightReference>::SafePointer(Renderer::ObjectNodeLightReference *);

// FUNCTION: 0x00462CE0 General::SafePointer<Renderer::ObjectNodeLightReference>::operator=
template General::SafePointer<Renderer::ObjectNodeLightReference> &General::SafePointer<
    Renderer::ObjectNodeLightReference>::operator=(Renderer::ObjectNodeLightReference *);
