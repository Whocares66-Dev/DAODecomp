#pragma once
#include "gfx/GFxObject.h"

struct GASLazyClassFactory
{
    typedef GASFunctionRef (*CreateFunc)(GASGlobalContext *);
    CreateFunc pCreateFunc;
    GPtr<GASObject> pOwner;

    GASLazyClassFactory()
    {
    }
    // 0x00928B10 builds {Register, 0}.
    GASLazyClassFactory(CreateFunc pcreateFunc) : pCreateFunc(pcreateFunc)
    {
    }
};
