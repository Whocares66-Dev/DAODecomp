// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxMatrix.h"

// FUNCTION: 0x009C4B20 GASMatrixObject::GetMatrixAsValuesArray
GASMatrixObject::GASMatrixArray *GASMatrixObject::GetMatrixAsValuesArray(GASStringContext *sc,
                                                                         GASMatrixObject::GASMatrixArray *values)
{
    if (!GetConstMemberRaw(sc, "a", &(*values)[0]))
        (*values)[0] = 1;
    if (!GetConstMemberRaw(sc, "b", &(*values)[1]))
        (*values)[1] = 0;
    if (!GetConstMemberRaw(sc, "c", &(*values)[2]))
        (*values)[2] = 0;
    if (!GetConstMemberRaw(sc, "d", &(*values)[3]))
        (*values)[3] = 1;
    if (!GetConstMemberRaw(sc, "tx", &(*values)[4]))
        (*values)[4] = 0;
    if (!GetConstMemberRaw(sc, "ty", &(*values)[5]))
        (*values)[5] = 0;
    return values;
}

// From src/ThirdParty_Scaleform/0x009C4CB0_FUN_009C4CB0.cpp
// FUNCTION: 0x009C4CB0
GMatrix2D GASMatrixObject::GetMatrix(GASEnvironment *env)
{
    GMatrix2D m;
    GASStringContext *psc = env->GetSC();
    GASValue v;
    if (GetConstMemberRaw(psc, "a", &v))
        m.M_[0][0] = (Float)v.ToNumber(env);
    else
        m.M_[0][0] = 1.0f;
    if (GetConstMemberRaw(psc, "b", &v))
        m.M_[1][0] = (Float)v.ToNumber(env);
    else
        m.M_[1][0] = 0.0f;
    if (GetConstMemberRaw(psc, "c", &v))
        m.M_[0][1] = (Float)v.ToNumber(env);
    else
        m.M_[0][1] = 0.0f;
    if (GetConstMemberRaw(psc, "d", &v))
        m.M_[1][1] = (Float)v.ToNumber(env);
    else
        m.M_[1][1] = 1.0f;
    if (GetConstMemberRaw(psc, "tx", &v))
        m.M_[0][2] = (Float)v.ToNumber(env);
    else
        m.M_[0][2] = 0.0f;
    if (GetConstMemberRaw(psc, "ty", &v))
        m.M_[1][2] = (Float)v.ToNumber(env);
    else
        m.M_[1][2] = 0.0f;
    return m;
}

// From src/ThirdParty_Scaleform/0x009C4DF0_FUN_009C4DF0.cpp
// FUNCTION: 0x009C4DF0
void GASMatrixObject::SetMatrix(GASEnvironment *env, const GMatrix2D &m)
{
    GASStringContext *psc = env->GetSC();
    SetConstMemberRaw(psc, "a", GASValue(m.M_[0][0]));
    SetConstMemberRaw(psc, "b", GASValue(m.M_[1][0]));
    SetConstMemberRaw(psc, "c", GASValue(m.M_[0][1]));
    SetConstMemberRaw(psc, "d", GASValue(m.M_[1][1]));
    SetConstMemberRaw(psc, "tx", GASValue(m.M_[0][2]));
    SetConstMemberRaw(psc, "ty", GASValue(m.M_[1][2]));
}

// From src/ThirdParty_Scaleform/0x009C4F20_FUN_009C4F20.cpp
// FUNCTION: 0x009C4F20
void GASMatrixObject::SetMatrixTwips(GASStringContext *psc, const GMatrix2D &m)
{
    SetConstMemberRaw(psc, "a", GASValue(m.M_[0][0]));
    SetConstMemberRaw(psc, "b", GASValue(m.M_[1][0]));
    SetConstMemberRaw(psc, "c", GASValue(m.M_[0][1]));
    SetConstMemberRaw(psc, "d", GASValue(m.M_[1][1]));
    SetConstMemberRaw(psc, "tx", GASValue(TwipsToPixels(GASNumber(m.M_[0][2]))));
    SetConstMemberRaw(psc, "ty", GASValue(TwipsToPixels(GASNumber(m.M_[1][2]))));
}

// FUNCTION: 0x009C60B0
GASMatrixObject::GASMatrixObject(GASEnvironment *penv) : GASObject()
{
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_Matrix));
    GMatrix2D identity;
    SetMatrix(penv, identity);
}
