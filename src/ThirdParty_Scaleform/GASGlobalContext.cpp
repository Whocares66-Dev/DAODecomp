#include "../../include/GASGlobalContext.h"

struct Rel { virtual void f0(); virtual void f1(); };

struct Rel2 { int a; Rel* r; };

// From src/ThirdParty_Scaleform/0x00939530_FUN_00939530.cpp
// FUNCTION: 0x00939530
GASGlobalContext::~GASGlobalContext() throw()
{
    m298.FUN_009536D0();
    if (o290) o290->vt->f(o290, 0);
    m278.FUN_00924890();
    m274.FUN_009357B0();
    m270.FUN_009151B0();
    m10.FUN_009B5D50();
}

