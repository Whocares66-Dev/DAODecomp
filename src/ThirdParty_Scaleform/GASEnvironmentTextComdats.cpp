// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxObject.h"
#include "gfx/GFunctions.h"
#include "gfx/GFxAction.h"

GASString (GASEnvironment::*MakeConstActionString())(const char *) const;

GASString (GASEnvironment::*MakeActionString())(const GFxString &) const;

#pragma inline_depth(0)
void EmitGASEnvHashEntryClear(
    GTL::ghashset_entry<GTL::ghash_node<GASString, GASValue, GASStringHashFunctor>,
                        GTL::ghash_node<GASString, GASValue, GASStringHashFunctor>::node_hashf> *e)
{
    e->clear();
}
#pragma inline_depth()

// FUNCTION: 0x00924480 std::ghashset_entry<GASString,GASValue,GASStringHashFunctor>::clear

GASString (GASEnvironment::*MakeActionStringFromBytes())(const char *) const;

// FUNCTION: 0x0092FD10 GASEnvironment::CreateString
GASString (GASEnvironment::*MakeActionStringFromWide())(const wchar_t *) const
{
    return &GASEnvironment::CreateString;
}
