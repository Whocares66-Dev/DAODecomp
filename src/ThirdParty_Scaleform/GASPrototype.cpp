// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxSprite.h"
#include "gfx/GFxObjectProto.h"
#include "gfx/GFxButton.h"
#include "gfx/GFxTextFormat.h"
#include "gfx/GASStyleSheetProto.h"
#include "gfx/GFxNumber.h"
#include "gfx/GFxStringObject.h"
#include "gfx/GFxArray.h"
#include "gfx/GFxDate.h"
#include "gfx/GFxTransform.h"
#include "gfx/GFxColorTransform.h"

// FUNCTION: 0x0096A330 GASPrototype<GASMovieClipObject,GASEnvironment>::InitFunctionMembers
template void GASPrototype<GASMovieClipObject>::InitFunctionMembers(GASStringContext *, const GASNameFunction *,
                                                                    GASObject *);

// FUNCTION: 0x0096A440 GASPrototype<GASMovieClipObject,GASEnvironment>::SetConstructor
template bool GASPrototype<GASMovieClipObject, GASEnvironment>::SetConstructor(GASStringContext *, const GASValue &);

// FUNCTION: 0x00971FF0 GASPrototype<GASButtonObject,GASEnvironment>::GetMemberRaw
template bool GASPrototype<GASButtonObject, GASEnvironment>::GetMemberRaw(GASStringContext *, const GASString &,
                                                                          GASValue *);

// FUNCTION: 0x009A3AC0 GASPrototype<GASTextFormatObject,GASEnvironment>::GetMemberRaw
template bool GASPrototype<GASTextFormatObject, GASEnvironment>::GetMemberRaw(GASStringContext *, const GASString &,
                                                                              GASValue *);

// FUNCTION: 0x009A3D60 GASPrototype<GASTextFormatObject,GASEnvironment>::AddInterface
template void GASPrototype<GASTextFormatObject, GASEnvironment>::AddInterface(GASStringContext *, int,
                                                                              GASFunctionObject *);

// FUNCTION: 0x009AC430 GASPrototype<GASStyleSheetObject,GASEnvironment>::InitFunctionMembers
template void GASPrototype<GASStyleSheetObject>::InitFunctionMembers(GASStringContext *, const GASNameFunction *,
                                                                     GASObject *);

// FUNCTION: 0x009AE370 GASPrototype<GASStyleSheetObject,GASEnvironment>::AddInterface
template void GASPrototype<GASStyleSheetObject, GASEnvironment>::AddInterface(GASStringContext *, int,
                                                                              GASFunctionObject *);

// FUNCTION: 0x009B33F0 GASPrototype<GASNumberObject,GASEnvironment>::GetMemberRaw
template bool GASPrototype<GASNumberObject, GASEnvironment>::GetMemberRaw(GASStringContext *, const GASString &,
                                                                          GASValue *);

// FUNCTION: 0x009B3680 GASPrototype<GASNumberObject,GASEnvironment>::AddInterface
template void GASPrototype<GASNumberObject, GASEnvironment>::AddInterface(GASStringContext *, int, GASFunctionObject *);

// FUNCTION: 0x009B5880 GASPrototype<GASStringObject,GASEnvironment>::GetMemberRaw
template bool GASPrototype<GASStringObject, GASEnvironment>::GetMemberRaw(GASStringContext *, const GASString &,
                                                                          GASValue *);

// FUNCTION: 0x009B8A60 GASPrototype<GASArrayObject,GASEnvironment>::GetMemberRaw
template bool GASPrototype<GASArrayObject, GASEnvironment>::GetMemberRaw(GASStringContext *, const GASString &,
                                                                         GASValue *);

// FUNCTION: 0x009B8CF0 GASPrototype<GASArrayObject,GASEnvironment>::AddInterface
template void GASPrototype<GASArrayObject, GASEnvironment>::AddInterface(GASStringContext *, int, GASFunctionObject *);

// FUNCTION: 0x009C3130 GASPrototype<GASDate,GASEnvironment>::GetMemberRaw
template bool GASPrototype<GASDate, GASEnvironment>::GetMemberRaw(GASStringContext *, const GASString &, GASValue *);

// FUNCTION: 0x009C33C0 GASPrototype<GASDate,GASEnvironment>::AddInterface
template void GASPrototype<GASDate, GASEnvironment>::AddInterface(GASStringContext *, int, GASFunctionObject *);

// FUNCTION: 0x009C4540 GASPrototype<GASTransformObject,GASEnvironment>::GetMemberRaw
template bool GASPrototype<GASTransformObject, GASEnvironment>::GetMemberRaw(GASStringContext *, const GASString &,
                                                                             GASValue *);

// FUNCTION: 0x009C8B70 GASPrototype<GASColorTransformObject,GASEnvironment>::GetMemberRaw
template bool GASPrototype<GASColorTransformObject, GASEnvironment>::GetMemberRaw(GASStringContext *, const GASString &,
                                                                                  GASValue *);

// FUNCTION: 0x009C8E00 GASPrototype<GASColorTransformObject,GASEnvironment>::AddInterface
template void GASPrototype<GASColorTransformObject, GASEnvironment>::AddInterface(GASStringContext *, int,
                                                                                  GASFunctionObject *);

// FUNCTION: 0x0096D3C0 GASPrototype<GASMovieClipObject,GASEnvironment>::AddInterface
template void GASPrototype<GASMovieClipObject, GASEnvironment>::AddInterface(GASStringContext *, int,
                                                                             GASFunctionObject *);

// FUNCTION: 0x009C32F0 GASPrototype<GASDate,GASEnvironment>::DoesImplement
template bool GASPrototype<GASDate, GASEnvironment>::DoesImplement(GASEnvironment *, const GASObject *) const;

// FUNCTION: 0x009C7880 GASPrototype<GASObject,GASEnvironment>::DoesImplement
template bool GASPrototype<GASObject, GASEnvironment>::DoesImplement(GASEnvironment *, const GASObject *) const;

// FUNCTION: 0x009C8D30 GASPrototype<GASColorTransformObject,GASEnvironment>::DoesImplement
template bool GASPrototype<GASColorTransformObject, GASEnvironment>::DoesImplement(GASEnvironment *,
                                                                                   const GASObject *) const;
