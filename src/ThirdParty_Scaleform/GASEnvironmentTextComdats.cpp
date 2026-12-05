// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxObject.h"
#include "gfx/GFunctions.h"
#include "gfx/GFxAction.h"

// FUNCTION: 0x0091FA10 GASEnvironment::CreateConstString
GASString (GASEnvironment::*MakeConstActionString())(const char *) const
{
    return &GASEnvironment::CreateConstString;
}

// FUNCTION: 0x0091FA50 GASEnvironment::CreateString
GASString (GASEnvironment::*MakeActionString())(const GFxString &) const
{
    return &GASEnvironment::CreateString;
}

// FUNCTION: 0x00922FA0 GASEnvironment::GetTopIndex
int (GASEnvironment::*EmitEnvironmentGetTopIndex())() const
{
    return &GASEnvironment::GetTopIndex;
}

#pragma inline_depth(0)
void EmitGASEnvHashEntryClear(
    GTL::ghashset_entry<GTL::ghash_node<GASString, GASValue, GASStringHashFunctor>,
                        GTL::ghash_node<GASString, GASValue, GASStringHashFunctor>::node_hashf> *e)
{
    e->clear();
}
#pragma inline_depth()

// FUNCTION: 0x00924480 std::ghashset_entry<GASString,GASValue,GASStringHashFunctor>::clear

// FUNCTION: 0x0092A6A0 GASEnvironment::CreateString
GASString (GASEnvironment::*MakeActionStringFromBytes())(const char *) const
{
    return &GASEnvironment::CreateString;
}

// FUNCTION: 0x0092FD10 GASEnvironment::CreateString
GASString (GASEnvironment::*MakeActionStringFromWide())(const wchar_t *) const
{
    return &GASEnvironment::CreateString;
}
