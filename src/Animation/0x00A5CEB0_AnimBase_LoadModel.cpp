#include "AnimModelLods.h"

// FUNCTION: 0x00A5CEB0
bool AnimBase::LoadModel(void* a, unsigned int name, int b, int c, Math::Vector4f* d, void* e, int f)
{
    ECBase::ECString key;
    FormatModelKey(name, &key);
    bool ok = modelLods->LoadModel(a, key, name, b, c, f);
    if (ok) {
        SetPosition(d);
        SetOrientation(e);
    }
    return ok;
}
