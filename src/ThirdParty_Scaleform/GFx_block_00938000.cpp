// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"

extern const char g_gfxKeyCodeTable[];

struct GASActionBuffer_EnumerateOpVisitor : public GASObjectInterface::MemberVisitor
{
    GASEnvironment *pEnv;
    GFxActionLogger *pLogger;
    virtual void Visit(const GASString &name, const GASValue &val, UByte flags);
};

// Pushes an enumerated value and optionally logs it.
// From src/ThirdParty_Scaleform/0x00938260_FUN_00938260.cpp
// FUNCTION: 0x00938260
void GASActionBuffer_EnumerateOpVisitor::Visit(const GASString &name, const GASValue &, UByte)
{
    pEnv->Push(name);
    if (pLogger)
        pLogger->LogAction(g_gfxKeyCodeTable, name.ToCStr());
}

// From src/ThirdParty_Scaleform/0x00938700_FUN_00938700.cpp
// FUNCTION: 0x00938700 GASStringHash<GASMember>::find_CaseInsensitive
template GASStringHash<GASMember>::iterator GASStringHash<GASMember>::find_CaseInsensitive(const GASString &);

const char g_gfxKeyCodeTable[] = "---enumerate - Push: %s\n";
