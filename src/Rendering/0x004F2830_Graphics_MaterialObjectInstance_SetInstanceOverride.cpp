#include "Graphics/MaterialObjectInstance.h"

// FUNCTION: 0x004F2830
void Graphics::MaterialObjectInstance::SetInstanceOverride(void* instance, int clearAfterRender)
{
    MaterialObjectInstance* p;
    int c;
    if (instance == 0) {
        c = 0;
        p = (MaterialObjectInstance*)instance;
    } else {
        c = clearAfterRender;
        p = (MaterialObjectInstance*)instance;
    }
    unk48 = c;
    inst44 = p;
}
