// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxMatrix.h"

// Stores the six matrix components as the object's members.
// FUNCTION: 0x009C4DF0
void GASMatrixObject::SetMatrix(GASEnvironment* env, const GMatrix2D& m)
{
    GASStringContext* psc = env->GetSC();
    SetConstMemberRaw(psc, "a", GASValue(m.M_[0][0]));
    SetConstMemberRaw(psc, "b", GASValue(m.M_[1][0]));
    SetConstMemberRaw(psc, "c", GASValue(m.M_[0][1]));
    SetConstMemberRaw(psc, "d", GASValue(m.M_[1][1]));
    SetConstMemberRaw(psc, "tx", GASValue(m.M_[0][2]));
    SetConstMemberRaw(psc, "ty", GASValue(m.M_[1][2]));
}