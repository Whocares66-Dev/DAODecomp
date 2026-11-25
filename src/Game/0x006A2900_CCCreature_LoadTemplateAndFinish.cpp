#include "CCCreature.h"

// FUNCTION: 0x006A2900
int CCCreature::LoadTemplateAndFinish(void* resref, void* fields, void* tag)
{
    bool saved = modelBuildAllowed;
    modelBuildAllowed = false;
    int ok = LoadTemplate(resref, false, tag);
    modelBuildAllowed = saved;
    if (ok)
    {
        OnCreated((int)fields);
        return 1;
    }
    return 0;
}