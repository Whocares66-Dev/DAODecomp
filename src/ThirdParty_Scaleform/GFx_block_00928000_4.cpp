// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"
#include "gfx/GASStyleSheetCtorFunction.h"

// FUNCTION: 0x00928B10
void GASGlobalContext::FUN_00928B10(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_StyleSheet), GASLazyClassFactory(GASStyleSheetCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_StyleSheet),
                          GASValue(GetBuiltin(GASBuiltin_StyleSheet), GASValue::FUNCTION_11));
}
