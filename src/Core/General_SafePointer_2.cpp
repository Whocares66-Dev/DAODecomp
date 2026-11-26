#include "Renderer/ObjectNodeLightReference.h"
#include "General/SafePointerBodies.h"

// From src/Core/0x004629E0_General_SafePointer_SafePointer_constGeneral_SafePointer.cpp
// FUNCTION: 0x004629E0 General::SafePointer<Renderer::ObjectNodeLightReference>::SafePointer
template General::SafePointer<Renderer::ObjectNodeLightReference>::SafePointer(const General::SafePointer<Renderer::ObjectNodeLightReference>&);

// From src/Core/0x00462A10_General_SafePointer_operator.cpp
// FUNCTION: 0x00462A10 General::SafePointer<Renderer::ObjectNodeLightReference>::operator=
template General::SafePointer<Renderer::ObjectNodeLightReference>& General::SafePointer<Renderer::ObjectNodeLightReference>::operator=(const General::SafePointer<Renderer::ObjectNodeLightReference>&);

// From src/Core/0x00462CC0_General_SafePointer_SafePointer.cpp
// FUNCTION: 0x00462CC0 General::SafePointer<Renderer::ObjectNodeLightReference>::SafePointer
template General::SafePointer<Renderer::ObjectNodeLightReference>::SafePointer(Renderer::ObjectNodeLightReference*);

// From src/Core/0x00462CE0_General_SafePointer_operator.cpp
// FUNCTION: 0x00462CE0 General::SafePointer<Renderer::ObjectNodeLightReference>::operator=
template General::SafePointer<Renderer::ObjectNodeLightReference>& General::SafePointer<Renderer::ObjectNodeLightReference>::operator=(Renderer::ObjectNodeLightReference*);
