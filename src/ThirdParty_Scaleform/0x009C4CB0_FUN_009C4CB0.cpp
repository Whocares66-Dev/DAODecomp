// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxMatrix.h"

// Reads the six matrix components from the object's members, defaulting to identity.
// FUNCTION: 0x009C4CB0
GMatrix2D GASMatrixObject::GetMatrix(GASEnvironment* env)
{
    GMatrix2D m;
    GASStringContext* psc = env->GetSC();
    GASValue v;
    if (GetConstMemberRaw(psc, "a", &v)) m.M_[0][0] = (Float)v.ToNumber(env); else m.M_[0][0] = 1.0f;
    if (GetConstMemberRaw(psc, "b", &v)) m.M_[1][0] = (Float)v.ToNumber(env); else m.M_[1][0] = 0.0f;
    if (GetConstMemberRaw(psc, "c", &v)) m.M_[0][1] = (Float)v.ToNumber(env); else m.M_[0][1] = 0.0f;
    if (GetConstMemberRaw(psc, "d", &v)) m.M_[1][1] = (Float)v.ToNumber(env); else m.M_[1][1] = 1.0f;
    if (GetConstMemberRaw(psc, "tx", &v)) m.M_[0][2] = (Float)v.ToNumber(env); else m.M_[0][2] = 0.0f;
    if (GetConstMemberRaw(psc, "ty", &v)) m.M_[1][2] = (Float)v.ToNumber(env); else m.M_[1][2] = 0.0f;
    return m;
}