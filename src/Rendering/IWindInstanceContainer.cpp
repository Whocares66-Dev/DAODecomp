#include "Graphics/IWindInstanceContainer.h"

// From
// src/Rendering/0x00A55ED0_Graphics_IWindInstanceContainer_IWindInstanceContainer.cpp
// FUNCTION: 0x00A55ED0
inline __declspec(noinline) Graphics::IWindInstanceContainer::~IWindInstanceContainer()
{
}

void EmitIWindInstanceContainerDestructor(Graphics::IWindInstanceContainer *p)
{
    p->Graphics::IWindInstanceContainer::~IWindInstanceContainer();
}
