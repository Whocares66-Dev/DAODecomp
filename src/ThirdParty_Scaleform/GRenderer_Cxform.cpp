#include "gfx/GRenderer.h"

// SetIdentity and the constructor share one object in the exe (adjacent addresses): compiled together, the constructor
// knows SetIdentity keeps ecx (call SetIdentity; mov eax, ecx), as the original does.

// FUNCTION: 0x00979080
void GRenderer::Cxform::SetIdentity()
{
    M_[0][0] = 1.0f;
    M_[1][0] = 1.0f;
    M_[2][0] = 1.0f;
    M_[3][0] = 1.0f;
    M_[0][1] = 0.0f;
    M_[1][1] = 0.0f;
    M_[2][1] = 0.0f;
    M_[3][1] = 0.0f;
}

// FUNCTION: 0x009791D0
GRenderer::Cxform::Cxform()
{
    SetIdentity();
}
