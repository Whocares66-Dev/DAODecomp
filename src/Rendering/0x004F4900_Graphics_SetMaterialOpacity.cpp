#include "Graphics/MaterialStateOverride.h"

// FUNCTION: 0x004F4900
bool Graphics::MaterialStateOverride::SetMaterialOpacity(int id, float opacity)
{
    if (id == mode) {
        if (opacity >= 0.0f)
            SetOpacity(opacity);
        dirty = true;
        return true;
    }
    return false;
}
