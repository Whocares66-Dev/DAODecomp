#pragma once
#include "gfx/GFxObject.h"

struct GASLazyClassFactory
{
    typedef GASFunctionRef (*CreateFunc)(GASGlobalContext *);
    CreateFunc pCreateFunc;
    GPtr<GASObject> pOwner;

    GASLazyClassFactory(CreateFunc pcreateFunc = 0) : pCreateFunc(pcreateFunc)
    {
    }
};
