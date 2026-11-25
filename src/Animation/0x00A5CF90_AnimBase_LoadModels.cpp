#include "AnimModelLods.h"

// FUNCTION: 0x00A5CF90
bool AnimBase::LoadModels(void* a, unsigned int b, int name, int c, void* d, void* e, int f, void* g)
{
    ECBase::ECString key;
    FormatModelKey(b, &key);
    bool ok = modelLods->LoadModels(a, key, b, name, c, f, g);
    if (ok) {
        SetPosition(static_cast<Math::Vector4f*>(d));
        SetOrientation(e);
    }
    return ok;
}
