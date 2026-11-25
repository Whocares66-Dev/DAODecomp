#include "Graphics/MaterialObjectInstance.h"

// FUNCTION: 0x004F2810
void Graphics::MaterialObjectInstance::SetSemanticOverride(void* mat, int clear)
{
    MaterialSemantic* s;
    int c;
    if (mat == 0) {
        c = 0;
        s = 0;
    } else {
        c = clear;
        s = (MaterialSemantic*)mat;
    }
    semanticOverride.second = c;
    semanticOverride.first = s;
}
