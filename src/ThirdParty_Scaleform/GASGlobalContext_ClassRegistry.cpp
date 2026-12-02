// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GASLazyClassFactory.h"
#include "gfx/GFxArray.h"
#include "gfx/GFxNumber.h"
#include "gfx/GFxStringObject.h"
#include "gfx/GFxBoolean.h"
#include "gfx/GASSoundCtorFunction.h"
#include "gfx/GASColorCtorFunction.h"
#include "gfx/GASButtonCtorFunction.h"
#include "gfx/GFxMovieClipLoader.h"
#include "gfx/GASLoadVarsLoaderCtorFunction.h"
#include "gfx/GFxStage.h"
#include "gfx/GFxSelection.h"
#include "gfx/GFxAsBroadcaster.h"
#include "gfx/GFxMouse.h"
#include "gfx/GASTextFieldCtorFunction.h"
#include "gfx/GFxTextFormat.h"
#include "gfx/GFxDate.h"
#include "gfx/GASTransformCtorFunction.h"
#include "gfx/GASMatrixCtorFunction.h"
#include "gfx/GFxPoint.h"
#include "gfx/GASRectangleCtorFunction.h"
#include "gfx/GASColorTransformCtorFunction.h"
#include "gfx/GFxCapabilities.h"
#include "gfx/GASImeCtorFunction.h"
#include "gfx/GFxExternalInterface.h"
#include "gfx/GFxBitmapData.h"

// The built-in classes the global context creates on first use: each one is
// entered in LazyClasses with its Register function and named in the package
// object by a lazily resolved function value.

// FUNCTION: 0x0093AD80
void GASGlobalContext::FUN_0093AD80(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_Array), GASLazyClassFactory(GASArrayCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_Array),
                          GASValue(GetBuiltin(GASBuiltin_Array), GASValue::FUNCTION_11));
}

// FUNCTION: 0x0093AE20
void GASGlobalContext::FUN_0093AE20(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_Number), GASLazyClassFactory(GASNumberCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_Number),
                          GASValue(GetBuiltin(GASBuiltin_Number), GASValue::FUNCTION_11));
}

// FUNCTION: 0x0093AEC0
void GASGlobalContext::FUN_0093AEC0(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_String), GASLazyClassFactory(GASStringCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_String),
                          GASValue(GetBuiltin(GASBuiltin_String), GASValue::FUNCTION_11));
}

// FUNCTION: 0x0093AF60
void GASGlobalContext::FUN_0093AF60(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_Boolean), GASLazyClassFactory(GASBooleanCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_Boolean),
                          GASValue(GetBuiltin(GASBuiltin_Boolean), GASValue::FUNCTION_11));
}

// FUNCTION: 0x0093B000
void GASGlobalContext::FUN_0093B000(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_Sound), GASLazyClassFactory(GASSoundCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_Sound),
                          GASValue(GetBuiltin(GASBuiltin_Sound), GASValue::FUNCTION_11));
}

// FUNCTION: 0x0093B0A0
void GASGlobalContext::FUN_0093B0A0(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_Color), GASLazyClassFactory(GASColorCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_Color),
                          GASValue(GetBuiltin(GASBuiltin_Color), GASValue::FUNCTION_11));
}

// FUNCTION: 0x0093B140
void GASGlobalContext::FUN_0093B140(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_Button), GASLazyClassFactory(GASButtonCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_Button),
                          GASValue(GetBuiltin(GASBuiltin_Button), GASValue::FUNCTION_11));
}

// FUNCTION: 0x0093B1E0
void GASGlobalContext::FUN_0093B1E0(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_MovieClipLoader),
                    GASLazyClassFactory(GASMovieClipLoaderCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_MovieClipLoader),
                          GASValue(GetBuiltin(GASBuiltin_MovieClipLoader), GASValue::FUNCTION_11));
}

// FUNCTION: 0x0093B280
void GASGlobalContext::FUN_0093B280(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_LoadVars), GASLazyClassFactory(GASLoadVarsLoaderCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_LoadVars),
                          GASValue(GetBuiltin(GASBuiltin_LoadVars), GASValue::FUNCTION_11));
}

// FUNCTION: 0x0093B320
void GASGlobalContext::FUN_0093B320(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_Stage), GASLazyClassFactory(GASStageCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_Stage),
                          GASValue(GetBuiltin(GASBuiltin_Stage), GASValue::FUNCTION_11));
}

// FUNCTION: 0x0093B3C0
void GASGlobalContext::FUN_0093B3C0(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_Selection), GASLazyClassFactory(GASSelectionCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_Selection),
                          GASValue(GetBuiltin(GASBuiltin_Selection), GASValue::FUNCTION_11));
}

// FUNCTION: 0x0093B460
void GASGlobalContext::FUN_0093B460(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_AsBroadcaster), GASLazyClassFactory(GASAsBroadcasterCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_AsBroadcaster),
                          GASValue(GetBuiltin(GASBuiltin_AsBroadcaster), GASValue::FUNCTION_11));
}

// FUNCTION: 0x0093B500
void GASGlobalContext::FUN_0093B500(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_Mouse), GASLazyClassFactory(GASMouseCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_Mouse),
                          GASValue(GetBuiltin(GASBuiltin_Mouse), GASValue::FUNCTION_11));
}

// FUNCTION: 0x0093B5A0
void GASGlobalContext::FUN_0093B5A0(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_TextField), GASLazyClassFactory(GASTextFieldCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_TextField),
                          GASValue(GetBuiltin(GASBuiltin_TextField), GASValue::FUNCTION_11));
}

// FUNCTION: 0x0093B640
void GASGlobalContext::FUN_0093B640(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_TextFormat), GASLazyClassFactory(GASTextFormatCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_TextFormat),
                          GASValue(GetBuiltin(GASBuiltin_TextFormat), GASValue::FUNCTION_11));
}

// FUNCTION: 0x0093B6E0
void GASGlobalContext::FUN_0093B6E0(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_Date), GASLazyClassFactory(GASDateCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_Date),
                          GASValue(GetBuiltin(GASBuiltin_Date), GASValue::FUNCTION_11));
}

// FUNCTION: 0x0093B780
void GASGlobalContext::FUN_0093B780(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_Transform), GASLazyClassFactory(GASTransformCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_Transform),
                          GASValue(GetBuiltin(GASBuiltin_Transform), GASValue::FUNCTION_11));
}

// FUNCTION: 0x0093B820
void GASGlobalContext::FUN_0093B820(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_Matrix), GASLazyClassFactory(GASMatrixCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_Matrix),
                          GASValue(GetBuiltin(GASBuiltin_Matrix), GASValue::FUNCTION_11));
}

// FUNCTION: 0x0093B8C0
void GASGlobalContext::FUN_0093B8C0(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_Point), GASLazyClassFactory(GASPointCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_Point),
                          GASValue(GetBuiltin(GASBuiltin_Point), GASValue::FUNCTION_11));
}

// FUNCTION: 0x0093B960
void GASGlobalContext::FUN_0093B960(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_Rectangle), GASLazyClassFactory(GASRectangleCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_Rectangle),
                          GASValue(GetBuiltin(GASBuiltin_Rectangle), GASValue::FUNCTION_11));
}

// FUNCTION: 0x0093BA00
void GASGlobalContext::FUN_0093BA00(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_ColorTransform),
                    GASLazyClassFactory(GASColorTransformCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_ColorTransform),
                          GASValue(GetBuiltin(GASBuiltin_ColorTransform), GASValue::FUNCTION_11));
}

// FUNCTION: 0x0093BAA0
void GASGlobalContext::FUN_0093BAA0(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_Capabilities), GASLazyClassFactory(GASCapabilitiesCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_Capabilities),
                          GASValue(GetBuiltin(GASBuiltin_Capabilities), GASValue::FUNCTION_11));
}

// FUNCTION: 0x0093BB40
void GASGlobalContext::FUN_0093BB40(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_IME), GASLazyClassFactory(GASImeCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_IME), GASValue(GetBuiltin(GASBuiltin_IME), GASValue::FUNCTION_11));
}

// FUNCTION: 0x0093BBE0
void GASGlobalContext::FUN_0093BBE0(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_ExternalInterface),
                    GASLazyClassFactory(GASExternalInterfaceCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_ExternalInterface),
                          GASValue(GetBuiltin(GASBuiltin_ExternalInterface), GASValue::FUNCTION_11));
}

// FUNCTION: 0x0093BC80
void GASGlobalContext::FUN_0093BC80(GASStringContext *sc, GASObject *package)
{
    LazyClasses.add(GetBuiltin(GASBuiltin_BitmapData), GASLazyClassFactory(GASBitmapDataCtorFunction::Register));
    package->SetMemberRaw(sc, GetBuiltin(GASBuiltin_BitmapData),
                          GASValue(GetBuiltin(GASBuiltin_BitmapData), GASValue::FUNCTION_11));
}
